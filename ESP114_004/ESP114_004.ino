#define Modele "ESP"
#define NumESP 113
#define NumVersion "_037_HAdualcore"  //    30/12/2026


//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// HOME ASSISTANT EN DUALCORE
#include <WiFi.h>
const char* ssid = "**";
const char* password = "**";
const String expectedToken = "**";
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
volatile unsigned long LastMillisInfoFromESPB; //'volatile' car utilisé dans une IRQ cf règle d'or
volatile int intPhaseRecInfo = 0; //'volatile' car utilisé dans une IRQ cf règle d'or
volatile byte numBitaRecevoir; //'volatile' car utilisé dans une IRQ cf règle d'or
//
const byte numMaxBitaRecevoir = 5;//0 1 2 3 4 5 soit 6 bits Data
volatile byte  BitRecuDeESPB[numMaxBitaRecevoir+1] = {0,0,0,0,0,0}; //'volatile' car utilisé dans une IRQ cf règle d'or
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
//Règle d'or sur ESP32 : Toute variable globale partagée 
//entre une fonction d'interruption (IRAM_ATTR) et le reste du programme 
//(ou partagée entre le Core 0 et le Core 1 sans mutex) 
//doit obligatoirement être déclarée volatile.

void IRAM_ATTR fonction_IRQPulseInfoFromESPB() {
  if ((millis() - LastMillisInfoFromESPB) > 100) {
    if (IsInitSystem) {
      switch (intPhaseRecInfo) {
        case 0 : //rien en cours on reçoit le pulse bit start
          intPhaseRecInfo = 1;
          numBitaRecevoir = 0;
          break;
        case 1 : //reception en cours
          if (numBitaRecevoir <= numMaxBitaRecevoir) {
            BitRecuDeESPB[numBitaRecevoir] = digitalRead(PinX0_DataInOut);
            numBitaRecevoir ++;
          } else {
            intPhaseRecInfo = 2; // info reçue et non encore lue (bit STOP)
          }
          break;
      }//end switch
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
  Serial2.begin(9600, SERIAL_8N1, PinRX2, PinTX2);  //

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
    Serial2.print(strCde);Serial2.println("\r");
  } else {
    Serial.println(">>>" + strCde);
    Serial2.println(strCde);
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
}//end GESTION_FIN_RECEPTION_FROM_ESPB()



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
    strenvoi_C0 += "<div style='color: red; font-weight: bold;'>";
    strenvoi_C0 += "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\r\n";
    strenvoi_C0 += "   PROBLEME HOME ASSISTANT     \r\n";
    strenvoi_C0 += "       SUR RASBERRY PI     \r\n";
    strenvoi_C0 += "        delai > 10 mn   \r\n";
    strenvoi_C0 += "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\r\n\r\n\r\n";
    strenvoi_C0 += "</div>";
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
  // 1. On passe le type de contenu en HTML
  client.print("HTTP/1.1 200 OK\r\n");
  client.print("Content-Type: text/html; charset=utf-8\r\n");
  client.print("Connection: close\r\n\r\n"); 
  // 2. Structure HTML minimale pour adapter l'écran au smartphone
  client.print("<!DOCTYPE html><html><head>");
  client.print("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
  client.print("<style>");
  // Ajustez '22px' selon la taille souhaitée (ex: 20px, 24px, 28px...)
  client.print("body { font-family: monospace; font-size: 22px; margin: 15px; background-color: #ffffff; color: #000000; }");
  client.print("pre { white-space: pre-wrap; word-wrap: break-word; }"); // Conserve vos sauts de ligne \r\n et évite de déborder de l'écran
  client.print("</style></head><body><pre>");
  // 3. Envoi du texte
  client.println(strenvoi_C0);
  // 4. Fermeture de la page
  client.print("</pre></body></html>");
}

void verifierExpirationDonnees_Core0() {
  if (!donneesExpirees_C0 && (millis() - derniereReceptionHA_C0 >= DELAI_EXPIRATION_HA_C0)) {
    donneesExpirees_C0 = true;
  }
}



