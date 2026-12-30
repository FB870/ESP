#define Modele "ESP"
#define NumESP 113
#define NumVersion "_036_HAdualcore"  //    30/12/2026

// Wi-Fi et le serveur Web  (Core 0), là où server.begin() a été lancé.
// autres traitements (capteurs, écrans, relais, calculs) sur le Core 1 = dans la loop()
/*
1. Répartition idéale des rôles : verifierConnexionWifi_Core0() et tout le serveur HTTP tournent 
dans tacheReseauCore0() sur le Core 0. Votre loop() sur le Core 1 est totalement vide 
et prête pour vos autres traitements.
2. Sécurité anti-crash (xMutex) : La création de la réponse dans fabriquestrenvoi() 
et la mise à jour dans /val verrouillent brièvement les variables (String) le temps de la copie, 
puis relâchent le verrou avant d'envoyer les données sur le réseau.
3. Correction d'un piège sur return : Dans tacheReseauCore0(), j'ai remplacé le return; 
de votre ancien code par un else pour ne jamais quitter la boucle infinie for (;;) 
de la tâche (quitter une tâche FreeRTOS sans la supprimer fait redémarrer l'ESP32).
4. En-tête HTTP propre dans reponsehtml1() : J'ai ajouté Content-Type: text/plain; charset=utf-8 
et Connection: close avant la ligne vide pour que tous les navigateurs et Home Assistant 
affichent correctement les sauts de ligne et clôturent la connexion instantanément.

• Cohérence totale du Core 0 : WiFi.begin(), server.begin(), server.available() et client.stop() sont tous exécutés par le même cœur (Core 0).
• Pile mémoire élargie (16384) : Évite tout risque de saturation mémoire lors de la manipulation des chaînes de caractères HTTP.
• vTaskDelay au lieu de delay : Dans l'attente de connexion au démarrage de tacheReseauCore0, vTaskDelay(pdMS_TO_TICKS(500)) laisse le système FreeRTOS du Core 0 
travailler normalement pendant que la puce Wi-Fi négocie avec votre box.

TRES IMPORTANT
Le principe d'or du Mutex sur ESP32 :
Verrouillez -> Copiez dans des variables locales -> Déverrouillez immédiatement -> Utilisez les copies.
Ne faites jamais d'affichage écran ou d'attente à l'intérieur du xMutex, 
sinon vous ralentiriez le Wi-Fi sur le Core 0.
• Zéro crash mémoire : Copier les String (lastmvt01, etc.) sous protection xMutex empêche le Core 0 de modifier une chaîne de caractères pendant que le Core 1 est en train de la lire (ce qui provoquerait un crash Guru Meditation Error).
• Aucune latence : Le verrou n'est maintenu que le temps de copier 4 variables, soit moins de 0,05 milliseconde.
*/
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// HOME ASSISTANT EN DUALCORE
#include <WiFi.h>
const char* ssid = "*";
const char* password = "*";
const String expectedToken = "*";
WiFiServer server(80);
WiFiClient client;
SemaphoreHandle_t xMutex;
//---VARIABLES RESERVEES CORE0------(sémaphore inutile)
String lastmvt00_C0 = "ERR";
String lastmvt01_C0 = "ERR";
String lastmvt02_C0 = "ERR";
String lastmvt03_C0 = "ERR";
String strHAdate_C0 = "";
String strHAheure_C0 = "";
String premiereLigne_C0 = "";
String strenvoi_C0 = "ERR";
unsigned long dernierCheckWifi_C0 = 0;
unsigned long dernierCheckExpiration_C0 = 0;
unsigned long timeoutClient_C0 = 0;
bool premiereLigneLue_C0 = false;
unsigned long derniereReceptionHA_C0 = 0;
const unsigned long DELAI_EXPIRATION_HA_C0 = 10UL * 60UL * 1000UL;
bool donneesExpirees_C0 = true;
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#define LFCR "\r\n"
#define PinLedA 22 //JAUNE
#define PinLedB 4 //BLEUE : durant envoi SMS
#define Pin_PulseInfoVersESPB 2    //VERT  PENDANT PULSE VERS 111
#define Pin_PulseInfoFromESPB 35
#define PinAlimModuleSMS 27
#define PinTouch 13  //n°GPIO
#define PinX0_DataInOut 12  //attention PIN 12 peut changer au boot ???
#define PinX1_Alim113OPE 14  //
//#define PinRX1 32  //
//#define PinTX1 33
#define PinRX2 16   //A7670  SMS
#define PinTX2 17

String strVersion = Modele + String(NumESP) + NumVersion;

//=== LE TEMPS  ========================================================================
unsigned long TimeMicrosEachLoop, LastTimeMicrosEachLoop;
unsigned long TimeMicrosIRQComFbRec;
int CompteurSecondes = 0;
bool isdemiseconde = true;
int Compteur1minuteApresStart = 60;
int Compteur30secondesApresStart = 30;

//=== LED ===============================================================================
int EtatLedB, EtatLedA ;

//=========== SMS et Xchange avec 111=============
int intPhaseProcessSMS = 0;
unsigned long TimeMicrosStartPhase = 0;
unsigned long TimeMicrosPreviousPhase = 0;
unsigned long TimeMicrosStartProcessSMS;
int CptRedoCEREG;
bool isarefairecase101;
String strMemoCEREG;
int DureeMaxPhase = 10; //en secondes
int PhaseSiDureeMaxAtteinte = 40;
String StrRecSerial1 = "";
char charData;
String strRecA7670 ,strRecA7670old ;
bool boolpourcontinuerenvoisms;
bool isEnvoiSMSreussi;
int intTentativeSMS;
String strMessageSMSaEnvoyer;
byte numSMSEnCours;

//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ
//IDEM SUR 111 et 113
int PhaseEnvoiInfoVersESPB = 0;
int TimeOutPhaseEnvoiInfoVersESPB = 0;
bool IsESPBOperationnel = false;
byte byteEtatAlimentationESPB = 0;
int PhaseAlimESPB = 0;
int TimeOutPhaseAlimESPB = 0;
unsigned long LastMillisInfoFromESPB;
int intPhaseRecInfo = 0;
byte numBitaRecevoir;
//
const byte numMaxBitaRecevoir = 5;//0 1 2 3 4 5 soit 6 bits Data
byte  BitRecuDeESPB[numMaxBitaRecevoir+1] = {0,0,0,0,0,0};
const int numMaxBitaTransmettre = 6; //0 à 5 le bit n°0 est le START tjrs à 1
byte byteBitVersESPB[numMaxBitaTransmettre+1] = {0,0,0,0,0,0}; //START + 4 data
//
byte byteInfoRecuDeESPB;
byte byteObjetRecuDeESPB;
int numBitaTransmettre = -1; //-1 aucun puis 0,1,2... jusque numMaxBitaTransmettre
byte EtatPin_PulseInfoVersESPB = LOW;
bool isTouslesBitsEmis;
bool isCommandeEnCours;
bool IsAckRecu;
byte byteCRExecRecu;
//
struct structPileEnvoi {
  byte numInfo;
  byte numpriority;  // 99 terminé    1 à 9 en attente de traitement
  uint16_t numinsertion;
  int timeoutcommande;
  bool withACK;
  bool withCR;
  String reference;
  }; 
byte numInfoCommandeEnCours;
int TimeOutCommandeEnCours; 
bool iswithACKcommandeEnCours;
bool iswithCRcommandeEnCours;
byte rangPileCommandeEnCours;
String strReferenceCommandEnCours;
//
byte numMaxPileEnvoi = 5; //0 à 5
const byte taillePileEnvoi = 6; // numMaxPileEnvoi + 1;
structPileEnvoi PileEnvoi[taillePileEnvoi]; 
byte nbatraiterPileEnvoi = 0;
uint16_t numerodinsertion = 0; //pour gérer l'ordre d'arrivée max 65535
//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ
//=== GENERAL
unsigned long CptLoop1 = 0;
unsigned long CptLoop1Old = 0;
unsigned long DeltaCptLoop1;
bool IsInitSystem = false;

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//       ROUTINES D'INTERRUPTIONS
void IRQ_BitRecuFromESPB();

void IRAM_ATTR fonction_IRQPulseInfoFromESPB() {
  Serial.print("$"); //
  if ((millis() - LastMillisInfoFromESPB) > 100) {
    if (IsInitSystem) {
      ////if (IsESPBOperationnel) {
        IRQ_BitRecuFromESPB();
      ////}
    }//end  if (IsInitSystem)
    //-----------
    LastMillisInfoFromESPB = millis();
  }// end if ((millis() - LastMillisInfoFromESPB)
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup() {
  //------------------------------------------
  pinMode(PinX1_Alim113OPE, OUTPUT);
  digitalWrite(PinX1_Alim113OPE, LOW); //pas encore opérationnel
  //------------------------------------------ 
  pinMode(Pin_PulseInfoVersESPB, OUTPUT);
  EtatPin_PulseInfoVersESPB = HIGH; //pulse et HIGH sur phase de démarrage
  digitalWrite(Pin_PulseInfoVersESPB, EtatPin_PulseInfoVersESPB);
  //------------------------------------------ 
  pinMode(PinLedA, OUTPUT);
  EtatLedA = LOW;
  digitalWrite(PinLedA, EtatLedA);  
  pinMode(PinLedB, OUTPUT);
  EtatLedB = LOW;
  digitalWrite(PinLedB, EtatLedB);
  //------------------------------------------
  pinMode(PinAlimModuleSMS, OUTPUT);
  digitalWrite(PinAlimModuleSMS, LOW);
  //------------------------------------------
  pinMode(PinX0_DataInOut, INPUT);

  // MONITEUR PC
  Serial.begin(115200);
  TempoMilli(500);
  Serial.println("START");

  //MODULE A7670
  Serial1.begin(9600, SERIAL_8N1, PinRX2, PinTX2);  //

  //******* SMS ********************************************************
  //initialisation de la pile d'envoi des SMS et autres commandes
  for (int i = 0; i <= numMaxPileEnvoi; i++) {
    PileEnvoi[i].numpriority = 99;  //priorité 99 = cde terminée donc rang libre
  }//end for  

  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
  xMutex = xSemaphoreCreateMutex();
  if (xMutex == NULL) {
    Serial.println("Erreur critique : impossible de creer le Mutex");
    while(1); // Bloque le démarrage proprement
  }
  // On ne démarre PAS le Wi-Fi ici (car setup tourne sur Core 1).
  // On lance directement la tâche sur le Core 0 qui va tout initialiser elle-même :
  xTaskCreatePinnedToCore(
    tacheReseau_Core0,
    "TacheReseau",
    16384, // 16 Ko de pile pour une stabilité totale avec les String HTTP
    NULL,
    1,
    NULL,
    0      // Exécuté sur Core 0
  );
  //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

  //AUTORISER LES INTERRUPTIONS
  attachInterrupt(Pin_PulseInfoFromESPB, fonction_IRQPulseInfoFromESPB, CHANGE);

  LastTimeMicrosEachLoop = micros();
}  //END SETUP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
//    LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP   LOOP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void loop() {
  TimeMicrosEachLoop = micros();
  if (!IsInitSystem) {
    Serial.println("!!! INITIALISATION SYSTEM=========================================================");
    //-----INITIALISATION TERMINEE------------------
    IsInitSystem = true;       
    pinMode(PinX1_Alim113OPE, OUTPUT);
    digitalWrite(PinX1_Alim113OPE, HIGH); // opérationnel
    //------------------------------------------ 
    EtatPin_PulseInfoVersESPB = LOW; //pulse et LOW
    digitalWrite(Pin_PulseInfoVersESPB, EtatPin_PulseInfoVersESPB);    
    //------------------------------------------ 
    Serial.println("!!! FIN INITIALISATION SYSTEM=========================================================");
    //----------------------------------------------
  } else {
    //============SYSTEME DEJA INITIALISE============================================
    CptLoop1 += 1;  //Serial.println(CptLoop1);
    GESTION_TIMING();
    GESTION_SMS();    
  }  //end else de if (!IsInitSystem)
}  //END LOOP

// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP


void GESTION_TIMING() {
  int delaimicrosecondespour1demiseconde = 495000;  //int delaimicrosecondespour1seconde = 990000;
  if (TempoEcoulee(TimeMicrosEachLoop, LastTimeMicrosEachLoop, delaimicrosecondespour1demiseconde)) {
    //ICI TOUTES LES 1/2 secondes écoulées
    LastTimeMicrosEachLoop = TimeMicrosEachLoop;
    //EtatLedB = !EtatLedB;//clignotement led bleue
    //digitalWrite(PinLedB, EtatLedB);
    //-------------------------------//
    GESTION_EMISSION_BIT_VERS_ESPB(); //chaque 1/2 seconde
    //-------------------------------//
    isdemiseconde = !isdemiseconde;
    //--------------------------------
    if (isdemiseconde) {
      //=====ICI 1 FOIS PAR SECONDE===================================================================
      CompteurSecondes++;
      GESTION_FIN_RECEPTION_FROM_ESPB();      
      GESTION_COMMANDE_VERS_ESPB();
      GESTION_PILEENVOI();
      //if ( CompteurSecondes == 10) { esp_light_sleep_start();}
      //=====ICI FIN DE LA SECTION 1 FOIS PAR SECONDE===================================================================
    }//end if (isdemiseconde)
  }//end if (TempoEcoulee
}//END  GESTION_TIMING();

void TempoMilli(int ms) {
  //Tempo em ms sans utiliser delay() qui n'est pas interruptible
  unsigned long millis1 = millis();
  while ((millis() - millis1) < ms) {}
}

bool TempoEcoulee(unsigned long timenow, unsigned long timelast, unsigned long duree) {
  unsigned long timeantirebond = timelast + duree;
  if (timeantirebond > timelast) {
    return ((timenow > timeantirebond) or (timenow < timelast));
  } else {
    return ((timenow > timeantirebond) and (timenow < timelast));
  }
}  //end TempoEcoulee

//********************************************************************************
//********************************************************************************

void EnvoiA7670 (String strCde, bool withCR) {
  strRecA7670 = "";
  if (withCR) {
    Serial.print(">>>" + strCde);
    Serial1.print(strCde);Serial1.println("\r");
  } else {
    Serial.println(">>>" + strCde);
    Serial1.println(strCde);
  }
}  //end EnvoiA7670()

//*****************************************************************************
//*****************************************************************************
//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ
//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ
//IDEM SUR 111 et 113

void InsererCommandeDansPileEnvoiVersESPB(byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR) {      
    //priority 1 ACK 2 CR 3 alarme  4 secteur  5 eau  
     //recherche premier emplacement libre 
    byte ranglibre;
    bool trouve = false;
    String str;
    for (int i = 0; i <= numMaxPileEnvoi; i++) {
      if (PileEnvoi[i].numpriority == 99) {  //priorité 99 = cde terminée donc rang libre
        trouve = true;
        ranglibre = i;
        break;
      }
    }//end for  
    if (!trouve) {
      PushClientWifiTextArea("PILE PLEINE, COMMANDE NON TRAITEE !!", false);
    } else {
      //Serial.print("INSERTION PILE ranglibre = : ");Serial.print(ranglibre);
      //Serial.print(" info n° ");Serial.println(numinfo);
      nbatraiterPileEnvoi ++; //si passage de 0 à 1, sera traité dans GESTION_PILEENVOI
      numerodinsertion ++;
      //on rempli la pile 
      PileEnvoi[ranglibre].numInfo = numinfo; 
      PileEnvoi[ranglibre].numpriority = priority;
      PileEnvoi[ranglibre].numinsertion = numerodinsertion;
      PileEnvoi[ranglibre].timeoutcommande = timeoutcde;
      PileEnvoi[ranglibre].withACK = boolwithACK;
      PileEnvoi[ranglibre].withCR = boolwithCR;
      str = String(numinfo) + "-" + String(numerodinsertion);
      PileEnvoi[ranglibre].reference = str;
      str = "commande n° " + str + " prise en compte"; 
      PushClientWifiTextArea(str,false);
    }
}//end InsererCommandeDansPileEnvoiVersESPB
/*/
struct structPileEnvoi {
  byte numInfo;
  byte numpriority;  // 99 terminé    1 à 9 en attente de traitement
  uint16_t numinsertion;
  int timeoutcommande;
  bool withACK;
  bool withCR;
  }; 
byte numInfoCommandeEnCours;
int TimeOutCommandeEnCours; 
bool iswithACKcommandeEnCours;
bool iswithCRcommandeEnCours;
byte rangPileCommandeEnCours;
*/


void GESTION_PILEENVOI() { //appelé à CHAQUE SECONDE pour vérifier si une commande doit etre émise / retirée
  byte rangatraiterenpriorité;
  byte bestpriority , priority;
  uint16_t bestinsertion = 65535;   //la valeur max possible et remplacer par entier non signé
  if (nbatraiterPileEnvoi > 0) {
    if (isCommandeEnCours) {
      // il faut attendre commande en cours terminée ou timeout traité par GESTION_COMMANDE_VERS_ESPB()
      //est traité par ==> A GERER TIME OUT
    } else { //on cherche la commande suivante à envoyer si il y en a une
      //on cherche le rang de plus haute priorité avec le rang d'insertion le plus faible
      //Serial.println("---------------------------------------------------------------------------");
      //Serial.println("GESTION_PILEENVOI : pas de commande en cours => recherche nouvelle commande");
      bestpriority = 99; 
      for (int i = 0; i <= numMaxPileEnvoi; i++) { //parcourt la pile
        priority = PileEnvoi[i].numpriority ;
        if ((priority != 99) and (priority <= bestpriority)) {
          bestpriority = PileEnvoi[i].numpriority;
          if (PileEnvoi[i].numinsertion <= bestinsertion) {
            bestinsertion = PileEnvoi[i].numinsertion;
            rangatraiterenpriorité = i;
          }//end if
        }//endif
      }//end for  
      //et on lance la commande
      //Serial.print("GESTION_PILEENVOI : rangatraiterenpriorité = ");Serial.println(rangatraiterenpriorité);
      //Serial.print("GESTION_PILEENVOI : dépilage commande n° ");Serial.println(PileEnvoi[rangatraiterenpriorité].numInfo);
      rangPileCommandeEnCours = rangatraiterenpriorité;
      numInfoCommandeEnCours = PileEnvoi[rangatraiterenpriorité].numInfo;
      TimeOutCommandeEnCours = PileEnvoi[rangatraiterenpriorité].timeoutcommande;
      iswithACKcommandeEnCours = PileEnvoi[rangatraiterenpriorité].withACK;
      iswithCRcommandeEnCours = PileEnvoi[rangatraiterenpriorité].withCR;
      strReferenceCommandEnCours = PileEnvoi[rangatraiterenpriorité].reference;
      StartEnvoiCommandeVersESPB(numInfoCommandeEnCours , true);
    }//end if (isCommandeEnCours)  
  }//end if (nbatraiterPileEnvoi > 0)
}//end GESTION_PILEENVOI()

void StartEnvoiCommandeVersESPB(byte num , bool boolackattendu) {
  isCommandeEnCours = true;
  //Serial.println("----------------");
  //Serial.print("START ENVOI INFO VERS ESPB n° ");Serial.println(numInfoCommandeEnCours);
  if (NumESP == 111) { //IL FAUT ALIMENTER 113 AVANT DE POURSUIVRE
    PhaseEnvoiInfoVersESPB = 10; //GESTION_COMMANDE_VERS_ESPB() fait le reste appelé toutes les 1/2 secondes
  } else { //PAS BESOIN D'ALIMENTER 111
    PhaseEnvoiInfoVersESPB = 30; //GESTION_COMMANDE_VERS_ESPB() fait le reste appelé toutes les 1/2 secondes
  }
}//end void StartEnvoiCommandeVersESPB(


void GESTION_COMMANDE_VERS_ESPB() { //1 FOIS PAR SECONDE
  String str;
  if (isCommandeEnCours > 0) {
    TimeOutCommandeEnCours --;
    if (TimeOutCommandeEnCours <= 0) {
        str = "TIME OUT Commande n° " + strReferenceCommandEnCours;
        PushClientWifiTextArea(str, false);  
        FinCommandeEnCours();
    } else {
      //il y a une commande en cours
      switch (PhaseEnvoiInfoVersESPB) {
        //----------GESTION DEMARRAGE EVENTUEL DE ESPB-------------------------
        case 10 : //activation ESPB
          //Serial.println("PhaseEnvoiInfoVersESPB = 10 / alimentation ESPB");
          AlimentationESPB(1 , TimeOutCommandeEnCours + 10); //activation temporisée + 10 secondes
          TimeOutPhaseEnvoiInfoVersESPB = 5; //pour attendre ESPB opérationnel
          PhaseEnvoiInfoVersESPB = 20;
          //Serial.println("PhaseEnvoiInfoVersESPB = 20 / attente ESPB opérationnel");
          break;
        case 20 : //attente ESPB opérationnel
          TimeOutPhaseEnvoiInfoVersESPB --;
          if (digitalRead(PinX1_Alim113OPE) == HIGH) {
            IsESPBOperationnel = true;
            PhaseEnvoiInfoVersESPB = 30;
            //Serial.println("PhaseEnvoiInfoVersESPB = 30 / envoi info vers ESPB");
          } else {
            if (TimeOutPhaseEnvoiInfoVersESPB == 0) { PhaseEnvoiInfoVersESPB = 21;};
          }
          break;
        case 21 : //ECHEC :  ESPB non opérationnel
          PushClientWifiTextArea("ESP NON OPERATIONNEL, ANNULATION COMMANDE", false); 
          FinCommandeEnCours();
          break;
        //------------ESPB EST OPERATIONNEL---------------------  
        case 30 : // ESPB est opérationnel -> on déclenche le pulse d'envoi d'info
          StartEmissionBitVersESPB(); //envoi de la commande
          TimeOutPhaseEnvoiInfoVersESPB = 10; //pour l'envoi des bits d'info vers ESPB
          PhaseEnvoiInfoVersESPB = 40;
          //Serial.println("PhaseEnvoiInfoVersESPB = 40 // envoi message vers ESPB en cours");
          break;
        case 40 : // attendre la fin de l'envoi
          if (isTouslesBitsEmis) { 
            // ENVOI TERMINE SOIT OON ATTEND ACK ET/OU CR ou rien
            if (iswithACKcommandeEnCours) {
              TimeOutPhaseEnvoiInfoVersESPB = 10; //pour attendre l'ACK eventuel
              PhaseEnvoiInfoVersESPB = 50;
              //Serial.println("PhaseEnvoiInfoVersESPB = 50 / attente ACK de ESPB / Activation Time Out 10 secondes");
            } else if (iswithCRcommandeEnCours) {
              PhaseEnvoiInfoVersESPB = 60; //pour attendre CR fin commande, le time out est géré globalement au début de la procédure
            } else {
              //rien a attendre !
              PhaseEnvoiInfoVersESPB = 0; //on considère commande terminée
            }
          }
          TimeOutPhaseEnvoiInfoVersESPB --;
          if (TimeOutPhaseEnvoiInfoVersESPB == 0) { PhaseEnvoiInfoVersESPB = 41;};
          break;
        case 41 : // echec envoi 
          //Serial.println("PhaseEnvoiInfoVersESPB = 41");
          PushClientWifiTextArea("ECHEC envoi commande vers ESPB", false); 
          FinCommandeEnCours();
          break;
        case 50 : // attente ACK de ESPB après envoi commande
          if (IsAckRecu) {
            str = "ACK OK commande n° " + strReferenceCommandEnCours + "en cours" ;
            PushClientWifiTextArea(str, false);  
            PhaseEnvoiInfoVersESPB = 60;
            byteCRExecRecu = 0;
            //Serial.println("PhaseEnvoiInfoVersESPB = 60 / Attente CR d'exécution ou Time Out");
          } else {
            TimeOutPhaseEnvoiInfoVersESPB --;
            if (TimeOutPhaseEnvoiInfoVersESPB == 0) { PhaseEnvoiInfoVersESPB = 51;};
          }  
          break;
        case 51 : 
          //Serial.println("PhaseEnvoiInfoVersESPB = 51");
          str = "Time Out - ACK non reçu commande n° " + strReferenceCommandEnCours;
          PushClientWifiTextArea(str, false);  
          FinCommandeEnCours(); 
          break;
        case 60 : // ATTENTE CR FIN CDE
          if (byteCRExecRecu == 0) {
            //CR non reçu on continue d'attendre
          } else if (byteCRExecRecu == 3) {//CROK    
            str = "Exécution CR OK / commande n° " + strReferenceCommandEnCours;
            PushClientWifiTextArea(str, false); 
            FinCommandeEnCours();      
          } else { //==2// CR reçu NOK
            str = "Exécution CR NON OK / commande n° " + strReferenceCommandEnCours;
            PushClientWifiTextArea(str, false); 
            FinCommandeEnCours();
          }  
          break;
        case 99 :  
          //Serial.println("PhaseEnvoiInfoVersESPB = 99 / Fin commande en cours"); 
          break;
        default:
          break;
      }// end switch
    }//end if (TimeOutCommandeEnCours <= 0)  
  }//end if (isCommandeEnCours > 0)
} //END GESTION_COMMANDE_VERS_ESPB();
        

void FinCommandeEnCours() {  
  PileEnvoi[rangPileCommandeEnCours].numpriority = 99;
  isCommandeEnCours = false;
  PhaseEnvoiInfoVersESPB = 0;
  nbatraiterPileEnvoi --;
  if (nbatraiterPileEnvoi <= 0) { //il n'y aura plus rien a traiter par la gestion de pile
    //on peut donc couper l'alimentation de l'ESP113
    AlimentationESPB(3 , 0);//coupure alimenation sauf si Alim permanente
  }
}


void StartEmissionBitVersESPB() {
  isTouslesBitsEmis = false; 
  pinMode(PinX0_DataInOut, OUTPUT);
  uint8_t nombre = 1 + 2*numInfoCommandeEnCours; //le bit de START en tete
  for (int i = 0 ; i <= numMaxBitaTransmettre ; i++) { 
    byteBitVersESPB[i] = (nombre >> i) & 0x01;
  }
  IsAckRecu = false;
  numBitaTransmettre = 0; //cela déclenche le reste qui se fait par Gestion timing, 1 bit  toutes les 1/2 secondes
}


void GESTION_EMISSION_BIT_VERS_ESPB() { //APPELE TOUTES LES 1/2 SECONDES
  if (numBitaTransmettre >= 0) {
    if (numBitaTransmettre <= numMaxBitaTransmettre) {
      digitalWrite(PinX0_DataInOut, byteBitVersESPB[numBitaTransmettre] ); //positionneemnt data
      EtatPin_PulseInfoVersESPB = !EtatPin_PulseInfoVersESPB;       //alternativement pulse HIGH et LOW                           
      digitalWrite(Pin_PulseInfoVersESPB, EtatPin_PulseInfoVersESPB);
      //Serial.print("emission pulse bit n° ");Serial.println(numBitaTransmettre);
      numBitaTransmettre ++;
    } else { //fin de l'envoi de tous les bits
      EtatPin_PulseInfoVersESPB = !EtatPin_PulseInfoVersESPB;                                   ///pulse bit stop
      digitalWrite(Pin_PulseInfoVersESPB, EtatPin_PulseInfoVersESPB);
      //Serial.println("emission pulse bit STOP");
      numBitaTransmettre = -1;
      pinMode(PinX0_DataInOut, INPUT);
      isTouslesBitsEmis = true; 
    }
  }
}


void GESTION_FIN_RECEPTION_FROM_ESPB() { //APPELE TOUTES LES 1 SECONDE
  String str;
  if (intPhaseRecInfo == 2) { // 1 info à lire car tous les bits reçus
    //----partie info de 0 à 15
    byteInfoRecuDeESPB = 0 ;    
    for (int i = numMaxBitaTransmettre-3; i >= 0; i--) {
      byteInfoRecuDeESPB = BitRecuDeESPB[i] + 2*byteInfoRecuDeESPB;
    }
    //Serial.print("byteInfoRecuDeESPB=");Serial.println(byteInfoRecuDeESPB);
    //----partie objet : data 0-15 / ACK 16-31 /CRNOK 32-47 / CROK 48-63
    byteObjetRecuDeESPB = BitRecuDeESPB[numMaxBitaTransmettre-2] + 2*BitRecuDeESPB[numMaxBitaTransmettre-1];
    //Serial.print("byteObjetRecuDeESPB=");Serial.println(byteObjetRecuDeESPB);
    //----partie objet : data 0-15 / ACK 16-31 /CRNOK 32-47 / CROK 48-63
    //--------------------------------------------------------------------
    switch(byteObjetRecuDeESPB) {
      case 0 : //----data reçue
        if (isCommandeEnCours) {
          PushClientWifiTextArea("ANOMALIE : Info reçue de ESPB pendant gestion commande de ESPA", false); 
        } else {
          //pas de commande en cours COMMANDE RECUE A TRAITER
          //**********************************************************************************************
          TRAITEMENT_LOCAL_DE_LA_COMMANDE();
          //**********************************************************************************************
        }//end if (isCommandeEnCours)
        break;
      case 1 ://----ACK reçu
        if (PhaseEnvoiInfoVersESPB == 50) { 
          //ça tombe bien on est en attente d'ACK après une émission
          IsAckRecu = (byteInfoRecuDeESPB == numInfoCommandeEnCours) ;
          if (!IsAckRecu) {PushClientWifiTextArea("ANOMALIE : ACK ERRONE reçu de ESPB non attendu", false);}
        } else {
          PushClientWifiTextArea("ANOMALIE : ACK reçu de ESPB non attendu", false);
        }
        break;
      case 2 ://----CR NOK reçu
        byteCRExecRecu = 2;
        break;
      case 3 :
        byteCRExecRecu = 3;
        break;
    }//end switch
    byteInfoRecuDeESPB == 0; //pour ne pas tourner en boucle
    intPhaseRecInfo = 0; //permet une nouvelle réception
  }//end if (intPhaseRecInfo == 2) 
}//end GESTION_FIN_RECEPTION_FROM_ESPB()


void IRQ_BitRecuFromESPB() {
  //Serial.print("IRQ_BitRecuFromESPB / intPhaseRecInfo=");Serial.println(intPhaseRecInfo);
  switch (intPhaseRecInfo) {
    case 0 : //rien en cours on reçoit le pulse bit start
      intPhaseRecInfo = 1;
      numBitaRecevoir = 0;
      break;
    case 1 : //reception en cours
      if (numBitaRecevoir <= numMaxBitaRecevoir) {
        BitRecuDeESPB[numBitaRecevoir] = digitalRead(PinX0_DataInOut);
        //Serial.print("Bit reçu:");Serial.println(BitRecuDeESPB[numBitaRecevoir]);
        numBitaRecevoir ++;
      } else {
        intPhaseRecInfo = 2; // info reçue et non encore lue (bit STOP)
      }
      break;
  }//end switch
}//IRQ_BitRecuFromESPB()       



//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ
//µµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµµ



///////////////////////
void TRAITEMENT_LOCAL_DE_LA_COMMANDE() {
  switch (byteInfoRecuDeESPB) {
    case 0 :
      Serial.println("SIMULATION COMMANDE n° 0");
      //envoi ACK
      InsererCommandeDansPileEnvoiVersESPB(16+byteInfoRecuDeESPB , 1 , 10 , false, false); //(byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR)
      //envoi fin Cde
      InsererCommandeDansPileEnvoiVersESPB(48+byteInfoRecuDeESPB , 1 , 10 , false , false); //(byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR)
      break;
    default : //ENVOI SMS de 1 à 7
      StartSMS(byteInfoRecuDeESPB);
      break;
  } //end switch (byteInfoRecuDeESPB)
}


////////////////////////////////
//pour compatibilité avec 111
void PushClientWifiTextArea(String strtopush, bool withdate) {  //0 pas de date 1 date sans CR  2 date avec CR
  if (strtopush == "") { return; }
  if (withdate) {
    String strsep = "------- ";
    strtopush = strsep + LFCR + strtopush;
  } 
  Serial.println(strtopush);
}
void AlimentationESPB(byte newetatdemande , int dureeON) {
}


//****************************************************
//****************************************************
//****************************************************
//****************************************************

void StartSMS(byte numSMS) {
  numSMSEnCours = numSMS;
  switch (numSMSEnCours) {
    case 1 :
      strMessageSMSaEnvoyer = "Test SMS";
      break;
    case 2 :
      strMessageSMSaEnvoyer = "ALARME DECLENCHEE";
      break;
    case 3 :
      strMessageSMSaEnvoyer = "FIN ALARME";
      break;
    case 4 :
      strMessageSMSaEnvoyer = "220v HORS SERVICE";
      break;
    case 5 :
      strMessageSMSaEnvoyer = "220v OK";
      break;
    case 6 :
      strMessageSMSaEnvoyer = "PROBLEME EAU";
      break;
    case 7 :
      strMessageSMSaEnvoyer = "EAU OK";
      break;
  } //end switch (numSMSEnCours)

  //envoi ACK pour commande SMS
  InsererCommandeDansPileEnvoiVersESPB(16+numSMSEnCours , 1 , 10 , false , false);  // (byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR) 
  //
  EtatLedB = HIGH;
  digitalWrite(PinLedB, EtatLedB);
  TimeMicrosStartProcessSMS = micros();
  TimeMicrosPreviousPhase = TimeMicrosStartProcessSMS;
  CptRedoCEREG = 0;
  isEnvoiSMSreussi = false;
  NextPhaseProcess(10, "DEBUT PROCESS SMS CONTROLE", "ALIMENTATION MODULE A7670");
}

void GESTION_SMS() {
  if (intPhaseProcessSMS == 0) {
    return;
  }
  //---------------------------------------------
  //---------------------------------------------
  while (Serial1.available() > 0) {
    charData = Serial1.read();
    //charData &= 0x7F;
    Serial.print(charData);
    //-----------------------------------
    boolpourcontinuerenvoisms = ( (intPhaseProcessSMS == 120) and (charData == '>') );
    //-----------------------------------
    if (charData == 13) {  // Si le message se termine par un <CR> alors on traite le message
      //Serial.print("[CR] "); Serial.print("@");   Serial.print("@"); Serial.print(TimeMicrosStartPhase - TimeMicrosStartProcessSMS);  Serial.print(" #"); Serial.println(TimeMicrosStartPhase - TimeMicrosPreviousPhase);      
      strRecA7670 = StrRecSerial1;  //Serial.print("$$$ strRecA7670=");Serial.println(strRecA7670);
      StrRecSerial1 = "";     
      break;
    } else if (charData != 10) {        // On ignore le caractère LF (line feed)
      // Stockage des autres caractères de la phrase
      StrRecSerial1 += String(charData); 
    } else { //LF
      // Serial.print("[LF]");
    }//end if (charData == 13)
  }//END if/while (Serial1.available() > 0)
  //-----------------------------
  if (strRecA7670.indexOf("ERROR") >= 0) {
    NextPhaseProcess(990, "", "ERROR détecté"); 
  }
  //-----------------------------
  switch (intPhaseProcessSMS) {
    case 10:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 40;
      digitalWrite(PinAlimModuleSMS, HIGH);
      Serial.println("ALIMENTATION MODULE A7670");
      intTentativeSMS = 1;
      NextPhaseProcess(20, "", "attente de *ATREADY: 1"); 
      break;  
    //-----------------------------------------------------
    case 20:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 50; 
      if (strRecA7670.indexOf("*ATREADY: 1") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(50, "*ATREADY: 1 reçu", "attente de +CPIN");  //au lieu de 30 si carte sim attendue
      }
      break;  
    //-----------------------------------------------------
    // CODE PIN DESACTIVE : ON VA DIRECT EN 60 AU LIEU DE 30
    //-------------------------------------------------------
    case 30:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 40;
      if (strRecA7670.indexOf("+CPIN: SIM PIN") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(40, "+CPIN: SIM PIN reçu", "envoi code PIN");  
      }
      break;  //
    //-----------------------------------------------------
    case 40:
      DureeMaxPhase = 2;
      PhaseSiDureeMaxAtteinte = 60;
      EnvoiA7670("AT+CPIN=1234", true);  
      NextPhaseProcess(50, "", "attente réponse +CPIN: READY");
      break;  
    //-----------------------------------------------------
    case 50:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 60;
      if (strRecA7670.indexOf("+CPIN: READY") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(60, "+CPIN: READY reçu", "attente SMS DONE");  
      }
      break;  
    //-----------------------------------------------------
    case 60:
      DureeMaxPhase = 30;
      PhaseSiDureeMaxAtteinte = 70;
      if (strRecA7670.indexOf("SMS DONE") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(70, "SMS DONE reçu", "envoi AT+CMGF=1");  
      }
      break;  
    //-----------------------------------------------------
    case 70:
      DureeMaxPhase = 2;
      PhaseSiDureeMaxAtteinte = 80;
      EnvoiA7670("AT+CMGF=1", true);  //commande , true=ajout de \r ,
      NextPhaseProcess(80, "", "attente réponse OK sur AT+CMGF=1");
      break;  
    //-----------------------------------------------------
    case 80:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 90;
      if (strRecA7670.indexOf("OK") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(90, "OK reçu sur AT+CMGF=1", "envoi AT+CEREG?");  
      }
      break;  
    //-----------------------------------------------------
    case 90:
      DureeMaxPhase = 2;
      PhaseSiDureeMaxAtteinte = 110;
      EnvoiA7670("AT+CEREG?", true); 
      NextPhaseProcess(100, "", "attente réponse +CEREG:");
      break;  
    //-----------------------------------------------------
    case 100:
      DureeMaxPhase = 20;
      PhaseSiDureeMaxAtteinte = 110;
      if (strRecA7670.indexOf("+CEREG:") >= 0) {
        strMemoCEREG = strRecA7670;  //Serial.print(">>> strMemoCEREG=");Serial.println(strMemoCEREG);       
        strRecA7670 = "";        
        NextPhaseProcess(101, "+CEREG: reçu", "attente OK suite +CEREG");  
      }
      break;  
    //-----------------------------------------------------
    case 101:
      DureeMaxPhase = 20;
      PhaseSiDureeMaxAtteinte = 110;
      if (strRecA7670.indexOf("OK") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(102, "OK reçu sur +CEREG:", "Contrôle connexion"); 
      }
      break;
    //-----------------------------------------------------
    case 102:
      DureeMaxPhase = 5;
      PhaseSiDureeMaxAtteinte = 110;
      if (strMemoCEREG.indexOf("+CEREG: 0,11") >= 0) {
        isarefairecase101 = false;// 0,11 accepté 
      } else if (strMemoCEREG.indexOf("+CEREG: 0,1") >= 0) {
        isarefairecase101 = false;
      } else {
        isarefairecase101 = true;
      }
      //
      if (isarefairecase101) {
        if (CptRedoCEREG == 0) {
          Serial.println(">>> CEREG: différent de 0,1 => on attend 10 secondes et on recommence max 3 fois");
        }
        CptRedoCEREG ++;  //Serial.print(">>> CptRedoCEREG=");Serial.println(CptRedoCEREG);        
        NextPhaseProcess(103, "", "10 secondes d'attente");
      } else {
        NextPhaseProcess(110, "connexion CEREG 0,1 confirmée", "envoi numéro d'appel avec AT+CMGS" );  
      }
      break;
     //-----------------------------------------------------
    case 103: //ATTENTE
      AttenteProcess(10 , 104);
      break;
    //-----------------------------------------------------
    case 104:
      DureeMaxPhase = 2;
      PhaseSiDureeMaxAtteinte = 110;
      if (CptRedoCEREG <= 3) {
        NextPhaseProcess(90, "", "on recommence AT+CEREG");
      } else {
        CptRedoCEREG = 0;
        NextPhaseProcess(110 , "ECHEC attente +CEREG: 0,1" , "envoi numéro d'appel avec AT+CMGS"); 
      }
      break;  
    //-----------------------------------------------------
    case 110:
      DureeMaxPhase = 2;
      PhaseSiDureeMaxAtteinte = 130;
      EnvoiA7670("AT+CMGS=\"+33608484772\"", false);  //commande , true=ajout de \r ,
      NextPhaseProcess(120, "", "attente réponse > sur AT+CMGS");
      break;  
    //-----------------------------------------------------
    case 120:
      DureeMaxPhase = 30;
      PhaseSiDureeMaxAtteinte = 130;
      if (boolpourcontinuerenvoisms) {
        boolpourcontinuerenvoisms = false;
        strRecA7670 = "";
        NextPhaseProcess(130, " > reçu", "Envoi du texte");  
      }
      break;  
    //-----------------------------------------------------
    case 130:
      DureeMaxPhase = 5;
      PhaseSiDureeMaxAtteinte = 990;
      EnvoiA7670(strMessageSMSaEnvoyer, false);  
      //EnvoiA7670(LFCR, false);  
      EnvoiA7670("@" + String(intTentativeSMS), false);   
      EnvoiA7670(strMemoCEREG, false);   
      Serial1.println((char)26);          //CTRL Z
      NextPhaseProcess(140, "", "attente confirmation envoi SMS par +CMGS:");
      break; 
    //-----------------------------------------------------
    case 140: //attente confirmation de l'envoi
      DureeMaxPhase = 60;
      PhaseSiDureeMaxAtteinte = 990;
      if (strRecA7670.indexOf("+CMGS:") >= 0) {
        strRecA7670 = "";
        NextPhaseProcess(150, "SMS envoyé", "attente SMS envoyé OK");  
      }
      break;  
    //-----------------------------------------------------
    case 150:
      DureeMaxPhase = 60;      
      PhaseSiDureeMaxAtteinte = 990;
      if (strRecA7670.indexOf("OK") >= 0) {
        strRecA7670 = "";
        isEnvoiSMSreussi = true;
        NextPhaseProcess(990, "SMS envoyé OK", "Arrêt Alimentation module A7670 après tempo 10 secondes");   
      }
      break;  
     //-----------------------------------------------------
     //-----------------------------------------------------
     //ENVOI SMS FORCE BRUTE = SANS CONTROLE dans le cas où isEnvoiSMSreussi = false;
    case 800: //coupure alim module pour réinitialiser
      digitalWrite(PinAlimModuleSMS, LOW);
      AttenteProcess(10 , 805);
      break;
    //-----------------
    case 805: 
      digitalWrite(PinAlimModuleSMS, HIGH);
      AttenteProcess(10 , 810);
      break;
    //-----------------
    case 810: 
      EnvoiA7670("AT+CPIN=1234", true);  
      NextPhaseProcess(815, " ", "attente 30s suite Code PIN"); //le temps d'avoir SMS DONE + CEREG: 0,1
      break;
    //-----------------
    case 815: 
      AttenteProcess(30 , 820);
      break;
    //-----------------
    case 820: 
      EnvoiA7670("AT+CMGF=1", true);
      NextPhaseProcess(825, " ", "attente 10s suite AT+CMGF=1"); 
      break;
    //-----------------
    case 825: 
      AttenteProcess(10 , 830);
      break;
    //-----------------
    case 830: 
      EnvoiA7670("AT+CMGS=\"+33608484772\"", false);
      NextPhaseProcess(835, " ", "attente 5s suite AT+CMGS"); 
      break;
    //-----------------
    case 835: 
      AttenteProcess(5 , 840);
      break;
    //-----------------
    case 840: 
      EnvoiA7670(strMessageSMSaEnvoyer, false);  
      //EnvoiA7670(LFCR, false);  
      EnvoiA7670("@" + String(intTentativeSMS), false);   
      EnvoiA7670(strMemoCEREG, false); 
      Serial1.println((char)26);          //CTRL Z
      NextPhaseProcess(140, "", "attente confirmation envoi SMS par +CMGS:");
      break; 
    //-----------------------------------------------------
     //-----------------------------------------------------
     //-----------------------------------------------------
    case 990: //ATTENTE et CHOIX FIN
      if (isEnvoiSMSreussi) {
        AttenteProcess(3 , 998);
      } else {
        //echec envoi
        if (intTentativeSMS == 1) {
          intTentativeSMS = 2;
          NextPhaseProcess(800, "ENVOI n°2 SMS SANS CONTROLE ", " ");
        } else
          NextPhaseProcess(997, "", " ");
      }
      break;
    //-----------------------------------------------------
    case 997:
      Serial.print("!!!!!!!!!!!!!!!! ECHEC ENVOI SMS après ");Serial.print(intTentativeSMS);Serial.println(" tentatives !!!!!!!!!!!!!!!!!!!!!!!!");
      InsererCommandeDansPileEnvoiVersESPB(32+numSMSEnCours , 1 , 10 , false , false);  // (byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR) 
      NextPhaseProcess(999, " ", " ");
      break;
    //-----------------------------------------------------
    case 998:
      Serial.print("!!!!!!!!!!!!!!!! ENVOI SMS REUSSI (tentative n° ");Serial.print(intTentativeSMS);Serial.println(") !!!!!!!!!!!!!!!!!!!!!!!!");
      InsererCommandeDansPileEnvoiVersESPB(48+numSMSEnCours , 1 , 10 , false , false);  // (byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR) 
      NextPhaseProcess(999, " ", " ");
      break;
    //-----------------------------------------------------
    case 999:
      //on va garder le module durant un certain temps au cas ou nouvelle commande dans la foulée
      AttenteProcess(30 , 1000); //DUREE D'ATTENTE AVANT MODULE OFF
      break;  
    //-----------------------------------------------------
    case 1000:
      DureeMaxPhase = 10;
      PhaseSiDureeMaxAtteinte = 0;
      digitalWrite(PinAlimModuleSMS, LOW);
      NextPhaseProcess(0, "ARRET ALIMENTATION MODULE A7670", "FIN PROCESS SMS ");
      EtatLedB = LOW;
      digitalWrite(PinLedB, EtatLedB);
      break;  
    //------------------------------
    default:
      break;
  }  //end switch (intPhaseProcessSMS)
  //---------------------------------------------
  //---------------------------------------------  
  strRecA7670 = "";
  //---------------------------------------------
  //---------------------------------------------
  if (intPhaseProcessSMS != 0) {
    if (TempoEcoulee(micros(), TimeMicrosStartPhase, DureeMaxPhase * 1000000)) {
      if (PhaseSiDureeMaxAtteinte == 0) {
        digitalWrite(PinAlimModuleSMS, LOW);
        NextPhaseProcess(0, "!!! NON REPONSE", "!!! ARRET ALIMENTATION MODULE A7670");  //++ , str résultat, str next phase
      } else {
        //attente max atteinte mais on continue sur le process indiqué
        String strX = ">>>Temps limite atteint / Phase=" + String(intPhaseProcessSMS) + " ";
        NextPhaseProcess(PhaseSiDureeMaxAtteinte, strX, " ");  
      }  //end if (PhaseSiDureeMaxAtteinte == 0)
    }    //end if (TempoEcoulee
  }      //end if (intPhaseProcessSMS != 0)
}  //end GESTION_SMS()



void NextPhaseProcess(int Phase, String strPhaseA, String strPhaseB) {
  TimeMicrosStartPhase = micros();
  Serial.println();  Serial.println("*** " + strPhaseA);
  TimeMicrosPreviousPhase = TimeMicrosStartPhase;
  intPhaseProcessSMS = Phase;
  Serial.print("*** Phase ");  Serial.print(intPhaseProcessSMS);  Serial.println(" *** " + strPhaseB);  
}

int intmemoPhaseProcess;

void AttenteProcess(int delai , int nextphase) {
  if (intPhaseProcessSMS != intmemoPhaseProcess) {  //pour ne le faire qu'une fois
    intmemoPhaseProcess = intPhaseProcessSMS;
    TimeMicrosStartPhase = micros();
    DureeMaxPhase = delai;
    PhaseSiDureeMaxAtteinte = nextphase;
  }  
}


//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//CORE 0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0 CORE0
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
// CŒUR 0 (CORE 0) : INITIALISATION + GESTION DU WI-FI ET SERVEUR WEB
//////////////////////////////////////////////////////////////////////////////////////
//NE JAMAIS FAIRE D'AFFICHAGE SERIAL DANS LA BOUCLE INFINIE DE CORE 0 pour ne pas ralentier le Core 0 et le Wifi
//En FreeRTOS (sur ESP32), une fonction s'exécute toujours sur le cœur de la tâche qui l'appelle 

void tacheReseau_Core0(void * parameter) {
  // 1. INITIALISATION SUR LE CORE 0 (Avant la boucle infinie)
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  //
  while (WiFi.status() != WL_CONNECTED) {
    vTaskDelay(pdMS_TO_TICKS(500)); // Toujours utiliser vTaskDelay dans une tâche FreeRTOS !
    Serial.print(".");
  }
  Serial.print("\nIP de l'ESP32 (gere sur Core 0) : ");
  Serial.println(WiFi.localIP());
  server.begin(); // Créé et possédé par le Core 0 !
  //
  // 2. BOUCLE INFINIE DU SERVEUR SUR LE CORE 0
  for (;;) {
    verifierConnexionWifi_Core0();
    //
    // Vérification de l'expiration 1 fois par seconde
    if (millis() - dernierCheckExpiration_C0 >= 1000) {
      dernierCheckExpiration_C0 = millis();
      verifierExpirationDonnees_Core0();
    }
    //
    if (!client) {
      client = server.available();
      if (client) {
        premiereLigne_C0 = "";
        premiereLigneLue_C0 = false;
        timeoutClient_C0 = millis();
      }
    }
    if (client) {
      if (!client.connected() || (millis() - timeoutClient_C0 >= 2000)) {
        client.stop();
      } else {
        while (client.available()) {
          char c = client.read();
          if (!premiereLigneLue_C0) {
            if (c == '\n') {
              premiereLigneLue_C0 = true;
            } else if (c != '\r') {
              premiereLigne_C0 += c;
            }
          }
        }
        if (premiereLigneLue_C0) {
          traiterRequeteHTTP_Core0();
          client.stop();
        }
      }
    }
    // Pause obligatoire de 2 ms pour la pile Wi-Fi du Core 0
    vTaskDelay(pdMS_TO_TICKS(2));
  }
}


void traiterRequeteHTTP_Core0() {
  if (premiereLigne_C0.startsWith("GET /val?")) {
    int debutUrl = premiereLigne_C0.indexOf(' ') + 1;
    int finUrl = premiereLigne_C0.indexOf(' ', debutUrl);
    String url = premiereLigne_C0.substring(debutUrl, finUrl);
    if (extraireParametre_Core0(url, "k") == expectedToken) {
      derniereReceptionHA_C0 = millis();
      donneesExpirees_C0 = false;
      lastmvt00_C0 = extraireParametre_Core0(url, "lastmvt00");
      lastmvt01_C0 = extraireParametre_Core0(url, "lastmvt01");
      lastmvt02_C0 = extraireParametre_Core0(url, "lastmvt02");
      lastmvt03_C0 = extraireParametre_Core0(url, "lastmvt03");
      strHAdate_C0 = extraireParametre_Core0(url, "date"); 
      strHAheure_C0 = extraireParametre_Core0(url, "heure"); 
      reponsehtml1_Core0();
    } else {
      client.print("HTTP/1.1 401 Unauthorized\r\nConnection: close\r\n\r\nNO");
    }
  } 
  else if (premiereLigne_C0.startsWith("GET /etat?")) {
    int debutUrl = premiereLigne_C0.indexOf(' ') + 1;
    int finUrl = premiereLigne_C0.indexOf(' ', debutUrl);
    String url = premiereLigne_C0.substring(debutUrl, finUrl);
    if (extraireParametre_Core0(url, "k") == expectedToken) {
      reponsehtml1_Core0();
    } else {
      client.print("HTTP/1.1 401 Unauthorized\r\nConnection: close\r\n\r\nNO");
    }
  } 
  else {
    client.print("HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n");
  }
}


String extraireParametre_Core0(String url, String nomParam) {
  String cherche = nomParam + "=";
  int debut = url.indexOf(cherche);
  if (debut == -1) return "";
  debut += cherche.length();
  int fin = url.indexOf('&', debut);
  if (fin == -1) {
    fin = url.length();
  }
  return url.substring(debut, fin);
}

void verifierConnexionWifi_Core0() {
  unsigned long maintenant = millis();
  if ((WiFi.status() != WL_CONNECTED) && (maintenant - dernierCheckWifi_C0 >= 60000)) {
    WiFi.disconnect();
    WiFi.reconnect();
    dernierCheckWifi_C0 = maintenant;
  }
}

void fabriquestrenvoi_Core0() {
  strenvoi_C0 = ""; //utilisé uniquement par Core0 donc sémaphore inutile
  if (donneesExpirees_C0) {
    strenvoi_C0 += "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\r\n";
    strenvoi_C0 += "   PROBLEME HOME ASSISTANT     \r\n";
    strenvoi_C0 += "       SUR RASBERRY PI     \r\n";
    strenvoi_C0 += "        delai > 10 mn   \r\n";
    strenvoi_C0 += "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\r\n\r\n\r\n";
  }
  strenvoi_C0 += "DERNIER MOUVEMENT IL Y A :\r\n\r\n";
  strenvoi_C0 += "CHAMBRE : " + lastmvt01_C0 + LFCR;
  strenvoi_C0 += "ESCALIER : " + lastmvt02_C0 + LFCR;
  strenvoi_C0 += "GARAGE : " + lastmvt03_C0 + LFCR;
  strenvoi_C0 += "\r\n\r\nDERNIER ENVOI HOME ASSISTANT :\r\n";
  strenvoi_C0 += strHAdate_C0 + "  " + strHAheure_C0;
  strenvoi_C0 += "\r\n\r\nTEST ROUZEIX : " + lastmvt00_C0 + LFCR;
}//end fabriquestrenvoi_Core0() 


void reponsehtml1_Core0() {
  fabriquestrenvoi_Core0();
  client.print("HTTP/1.1 200 OK\r\n");
  client.print("Content-Type: text/plain; charset=utf-8\r\n");
  client.print("Connection: close\r\n\r\n");
  client.println(strenvoi_C0);
}

void verifierExpirationDonnees_Core0() {
  if (!donneesExpirees_C0 && (millis() - derniereReceptionHA_C0 >= DELAI_EXPIRATION_HA_C0)) {
    donneesExpirees_C0 = true;
  }
}


