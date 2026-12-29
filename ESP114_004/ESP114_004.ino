
bool IsSimulParametresDemarrage = false;

bool IsRapidTime = false;
unsigned long delaimicrosecondespour1demisecondeRapidTime = 150000;

bool IsAvecWifi = true;

//UTILISATION AVEC POINT d'ACCES MOBILE
bool IsOnlyFBGPix8 = false;
bool IsOnlyS23Puce = false;
String ADRESSE_IP_EXTERNE_PA_MOBILE_PERSO = "***********";  //Adresse de l'ESP via Point d'Accès pour accéder à page 2 et suivantes et revenir page 1

#define Modele "ESP"
#define NumESP 114_DUALCORE
#define NumVersion "_005"  //   12/12/2026

// PARAMETRAGE DE LA BOX/ROUTEUR (********) AVEC BAUX STATIQUES POUR LES 2 ESP 111 et 113
String IP_ESP_TO_CONNECT = "***********";
String ADRESSE_IP_EXTERNE_ROUZEIX = **********" + NumESP;

#define LFCR "\r\n"

//#define PinLedStatutESP 0 //0 à remettre //clignote jaune si connectée
#define PinLedStatutESP 0  // LED JAUNE  GPIO 4 pour ESP114 only // GPIO 0 pour ESP111
#define PinEnableESPB 21
#define PinIRQLedLinky 34    //input only
#define PinIRQPompe 35       //input only
#define PinCapteur1 36       //=VP input only
#define PinLedCommandable 2  //sortie commandable à distance LED VERTE
#define PinX0_DataInOut 12  //attention PIN 12 peut changer au boot ???
#define PinX1_Alim113OPE 22
#define PinX2_LedRouge 15     //LED ROUGE si pb PZEM 220OFF ou PB EAU = PinDataSMSE2
#define Pin_PulseInfoVersESPB 4  //déclenchement Info sur ESP ESPB
#define Pin_PulseInfoFromESPB 39 //VN  pour IRQ

#define PinAlarmON 26
#define PinAlarmOFF 27
#define PinAutorisationSirene 14
#define PinIRQAlarme 25


#define PinRX1 32  //PZEM
#define PinTX1 33

#define PinRX2 16  //TIC LINKY
#define PinTX2 17

//---------------------------

//sprintf -> https://gist.github.com/ArduinoBasics/6517378fc2ef9e851773837f301b1d55
#include <WiFi.h>
#include "FS.h"  // SI PB COMPILATION VERIFIER CARTE ESP32 DEV MODULE
#include "SD.h"
#include "SPI.h"
#include <PZEM004Tv30.h>      //Installed PZEM004Tv30@1.2.1 par Jakub Mandula
#include <ESP_Mail_Client.h>  //
//#include <ESPAsyncWebServer.h> //si envoi fichier image

String strVersion = Modele + String(NumESP) + NumVersion;
String EMAIL_TITLE = Modele + String(NumESP);
String EMAIL_SUBJECT = "from" + EMAIL_TITLE;

// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
/
//const char REPONSE_HTML1B[] = R"=====RAW=====(
//<!DOCTYPE html>
</html>
)=====RAW=====";

//=== COMMANDE A DISTANCE ===============================================================================
int EtatLedCommandable;
String strEtatLedCommandable, strColorCDE1, strfontweightCDE1;

//======================================================================================
//=== WIFI ========================================================
WiFiClient clientwifi;
//const char* SSID = "LES ANES DU ROUZEIX"; //inutile avec la routine ScanAndConnectSSID()
const char *password = "xxxx";
String strSSID = "#";
String strRSSI = "#";
int EtatLedStatutESP;
String bufferWifi;  // stores the HTTP request

//======================================================================================
//=== WEB_SERVER =======================================================================================
WiFiServer server(80);  // Set web server port number to (xxx)
String strClientName, strClientIP, strAppelLocal1OuDistant2;
int LaMinuteDeConnexionWS, NumReponseHTML, CptRqAjax;
int NbHeuresConnexionWS = 0;
int NbJoursConnexionWS = 0;
String strDateTimeTodayConnexionWS;

//============EMAIL=====================================
//https://github.com/mobizt/ESP-Mail-Client/tree/master/examples/SMTP
#define SMTP_HOST "smtp.gmail.com"  // identification du compte email utilisé pour l'envoi
#define SMTP_PORT 465
#define AUTHOR_EMAIL "***********"    //COMPTE D'ENVOI
#define AUTHOR_PASSWORD "************* "  //Application Password fourni par GMAIL
#define RECIPIENT_NAME "*************"                    // identification du destinataire
#define RECIPIENT_EMAIL "***********"   //DESTINATAIRE
SMTPSession smtp;
String strSendEmailReport;




//======================================================================================
//=== LE TEMPS + HEURE INTERNET ========================================================================
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600 * 0;
const int daylightOffset_sec = 3600 * 0;
struct tm timeinfo;
struct structDateTime {
  int year;
  int month;
  int mday;
  int wday;
  int hour;
  int min;
  int sec;
};

structDateTime structDateTimeGMT = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeToday = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeUnDuMoisPrec = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeJourAcheve = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeGraphJour = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeGraphMois = { 1900, 1, 1, 0, 0, 0, 0 };
structDateTime structDateTimeGraphAn = { 1900, 1, 1, 0, 0, 0, 0 };
//
int intGMT_yearOld = 0;
int DayDernierDimancheMars, DayDernierDimancheOctobre;
//---------------------
unsigned long TimeMicrosEachLoop, LastTimeMicrosCompteurSecondes;
int CompteurSecondesJour = 0;  //remis à 0 à 0h00,
String strDateTimeToday;
String strDateJourAcheve;
bool IsSynchroTimeInternet = false;
int DeltaGMTHeureEteHiver;
int IndexH2, IndexH2Precedent;
//-----------------------
bool IsBesoinResynchro = false;
bool isdemiseconde = true;
int Compteur1minuteApresStart = 60;
int Compteur30secondesApresStart = 30;
bool is0h5h = false;


//======================================================================================
//============ INTERRUPTION POMPE ======================================================
bool indicIRQPompe = false;
unsigned long nowIRQPompe;
unsigned long lastIRQPompe = 0;
int LaMinutePompe = 0;
int NbHeuresLastPompe = 0;
int CptIRQPompe = -1;
String strLocalTimeLastPompe;
bool NewIRQPompeValidee = false;

//======================================================================================
//============ SD CARD =================================================================
/* SD card attached to SPI bus as follows:
** MOSI - pin 23 on ESP32
** MISO - pin 19 on ESP32
** CLK - pin 18 on ESP32
** CS - pin 5
** normalement +5V mais avec ESP32 fonctionne en 3V3 - vérifié FB OK le 22/10/2024
*/
bool isSDcardOK;
String strSDcapacity;  //variable mise à jour par appel de la routine infoSDcapacity;



//======================================================================================
//============ FICHIERS =================================================================
String strNomFichierToday, strNomFichierJourAcheve;
int DeltaJoursGraph = 0;  //écart entre Today et JourDatasGraph
int DeltaMoisGraph = 0;
int DeltaAnGraph = 0;
bool isOKStartDatasToday, isOKStartDatasMois, isOKStartDatasAn;
String strGlobalCalcChemin_Repertoire;

String strlignefichierlu[300];
bool IsCompletJourAcheve = false;
bool IsCompletMoisAcheve = false;
bool IsCompletAnAcheve = false;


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



//======================================================================================
//=== GENERAL
unsigned long CptLoop1 = 0;
unsigned long CptLoop1Old = 0;
unsigned long DeltaCptLoop1;
bool IsInitSystem = false;
String strClientWifiTextArea = "";
String strcanvasheight;
bool boolEtatClignotantLedRouge = false;

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//       ROUTINES D'INTERRUPTIONS
void IRAM_ATTR fonction_IRQLedLinky() {
  if (isokForNewIRQLedLinky) {
    TimeStartIRQLedLinky = micros();  //on prend le time de la première impulsion, et non du dernier rebond
  }
  isIRQLedLinkyTraitementEnCours = true;
  isokForNewIRQLedLinky = false;
}

void IRAM_ATTR fonction_IRQPompe() {
  indicIRQPompe = true;
  nowIRQPompe = micros();
}


void IRAM_ATTR fonction_IRQAlarm() {
  if ((millis() - LastMillisAlarm) > 10) {
    CompteurIRQAlarm++;
    LastMillisAlarm = millis();
  }
}

void IRQ_BitRecuFromESPB();

void IRAM_ATTR fonction_IRQPulseInfoFromESPB() {
  //Serial.print("$"); //
  if ((millis() - LastMillisInfoFromESPB) > 100) {
    if (IsInitSystem) {
      if (IsESPBOperationnel) {
        IRQ_BitRecuFromESPB();
      }
    }//end  if (IsInitSystem)
    //-----------
    LastMillisInfoFromESPB = millis();
  }// end if ((millis() - LastMillisInfoFromESPB)
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
// SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP SETUP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup() {
  //--------- E/S
  pinMode(PinIRQLedLinky, INPUT);
  pinMode(PinIRQPompe, INPUT);
  pinMode(PinLedCommandable, OUTPUT);
  pinMode(PinLedStatutESP, OUTPUT);
  pinMode(PinCapteur1, INPUT);

  //SMS
  pinMode(PinEnableESPB,OUTPUT);
  AlimentationESPB(0,0);

  pinMode(PinX0_DataInOut, INPUT);
  pinMode(PinX1_Alim113OPE, INPUT);

  pinMode(PinX2_LedRouge, OUTPUT);  
  ActiverLEDRouge(2);

  pinMode(Pin_PulseInfoVersESPB,OUTPUT);
  EtatPin_PulseInfoVersESPB = LOW;
  digitalWrite(Pin_PulseInfoVersESPB, EtatPin_PulseInfoVersESPB);

  // ALARME
  pinMode(PinAlarmON, OUTPUT);
  digitalWrite(PinAlarmON, HIGH);  // actif niveau bas
  pinMode(PinAlarmOFF, OUTPUT);
  digitalWrite(PinAlarmOFF, HIGH);  // actif niveau bas
  AutorisationSirene = false;
  pinMode(PinAutorisationSirene, OUTPUT);
  digitalWrite(PinAutorisationSirene, !AutorisationSirene);  // actif niveau bas donc inactif niveau haut
  pinMode(PinIRQAlarme, INPUT);

  // COMMANDE A DISTANCE
  EtatLedCommandable = LOW;
  digitalWrite(PinLedCommandable, EtatLedCommandable);

  // MONITEUR PC
  Serial.begin(115200);
  TempoMilli(1000);
  Serial.println("START");

  //-------------NEW entrée TIC Linky
  Serial2.begin(9600, SERIAL_7E1, PinRX2, PinTX2);  //  RX/TX 7-bit Even parity 1 stop bit pour le Linky

  //------------ SD CARD
  isSDcardOK = TestSDcard();
  if (isSDcardOK) {
    infoSDcapacity();
    Serial.println("SD CARD OK");
    Serial.print("Used space / Total space = ");
    Serial.println(strSDcapacity);
  } else {
    Serial.println("PROBLEME SD CARD");
  }
  // WIFI
  if (IsAvecWifi) {
    CONNECT_WIFI();
    server.begin();  //START_WEB_SERVER
  }
  NbHeuresConnexionWS = 0;
  NbJoursConnexionWS = 0;
  //END START_WEB_SERVER

  //INITIALISATION DATE et HEURE
  Serial.println("INIT TIME =====================================");
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  GetTimeInternet();  //inclus MAJstrDateTimeToday()
  if (!IsSynchroTimeInternet) {
    Serial.println("Echec Synchro NTPserver - Restart dans 5 secondes");
    delay(5000);
    ESP.restart();
  }
  LastTimeMicrosCompteurSecondes = micros();
  LaMinuteDeConnexionWS = structDateTimeToday.min;
  strDateTimeTodayConnexionWS = strDateTimeToday;
  CalcNewIndexH2();
  Serial.print("strDateTimeToday = ");
  Serial.println(strDateTimeToday);
  Serial.print("INIT structDateTimeToday.min = ");
  Serial.println(structDateTimeToday.min);
  Serial.print("INIT structDateTimeToday.sec = ");
  Serial.println(structDateTimeToday.sec);
  Serial.println("=====================================");
  //END INITIALISATION DE L'HEURE


  //-------------EMAIL : permettra de suivre le déroulement sur le moniteur série
  smtp.callback(smtpCallback);  //


  //******* FICHIERS START ********************************************************
  structDateTimeGraphJour = structDateTimeToday;
  structDateTimeGraphMois = structDateTimeToday;
  structDateTimeGraphAn = structDateTimeToday;

  //******* SMS ********************************************************
  //initialisation de la pile d'envoi des SMS et autres commandes
  for (int i = 0; i <= numMaxPileEnvoi; i++) {
    PileEnvoi[i].numpriority = 99;  //priorité 99 = cde terminée donc rang libre
  }//end for  

  //RESYNCHRONISATION
  GetTimeInternet();  //inclus MAJstrDateTimeToday()
  if (!IsSynchroTimeInternet) {
    Serial.println("Echec Synchro NTPserver - Restart dans 5 secondes");
    delay(5000);
    ESP.restart();
  }
  MAJstrDateTimeToday();


  //AUTORISER LES INTERRUPTIONS
  attachInterrupt(PinIRQLedLinky, fonction_IRQLedLinky, RISING);
  attachInterrupt(PinIRQPompe, fonction_IRQPompe, FALLING);
  attachInterrupt(PinIRQAlarme, fonction_IRQAlarm, RISING);
  attachInterrupt(Pin_PulseInfoFromESPB, fonction_IRQPulseInfoFromESPB, CHANGE);


}  //END SETUP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void loop() {
  TimeMicrosEachLoop = micros();
  if (!IsInitSystem) {

      //------------------------------------------------------------------------------
      //si nécessaire création des fichiers d'initialisation début AN
      if (existFileByName(strNomFichierToday, 2)) {  // voir CalcChemin
        isOKStartDatasAn = RecupStartDatas(strNomFichierToday, 2);
      } else {
        isOKStartDatasAn = false;
      }
      if (!isOKStartDatasAn) {  //init données mois
        strIndexPZEMkWh_DebutAnNew = strIndexPZEMkWh;
        strIndexPZEMkWh_DebutAn = strIndexPZEMkWh;
        strIndexTicEAST_DebutAnNew = strIndexTicEAST;
        strIndexTicEAST_DebutAn = strIndexTicEAST;
        strIndexTicEAIT_DebutAnNew = strIndexTicEAIT;
        strIndexTicEAIT_DebutAn = strIndexTicEAIT;
        IsCompletAnAcheve = false;
        StockageDebutAn();
      }
      //---------------------------------------------------------------------------------------
      Serial.println();
      Serial.println("-------------------------INITIALISATION TERMINEE-------------------------");
      CalculNiveauCapteur1();  //***********MESURE NIVEAU EAU
      IsInitSystem = true;
      GetTimeInternet();  //inclus MAJstrDateTimeToday()
    } else {              //on continue d'attendre les données
      Serial.println("----------------------- ATTENTE PARAMETRE DEMARRAGE---------------------");
      Serial.print("NumEASF = ");
      Serial.println(NumEASF);  //TEST POUR UNE CONDITION INIT SUPPLEMENTAIRE
      Serial.print("IsOKPZEM = ");
      Serial.println(IsOKPZEM);
      Serial.print("CptTic = ");
      Serial.println(CptTic);
      Serial.print("CptPulseLed = ");
      Serial.println(CptPulseLed);
      GESTION_PZEM();
      GESTION_IRQ_LED_LINKY();
      GESTION_TICLINKY();
    } //FIN INITIALISATION SYSTEM=========================================================
  } else {  //============SYSTEME DEJA INITIALISE============================================
    GESTION_IRQ_LED_LINKY();
    //===========GESTION CONNEXIONS A FAIRE A CHAQUE LOOP
    CptLoop1 += 1;
    //Serial.println(CptLoop1);
    ///////////////////////////////////////////////////////////
    clientwifi = server.available();  // try to get client
    if (clientwifi) {                 // got client?
      //Serial.println("/Client");
      //boolean currentLineIsBlank = true;
      while (clientwifi.connected()) {
        IdentificationClient();
        //Serial.println("/ while clientwifi.connected");
        //######################################################################""""
        // CARACTERE RECU DU CLIENT ?
        if (clientwifi.available()) {
          // caractere reçu, on stocke jusqu'à la fin de ligne
          char c = clientwifi.read();  // read 1 byte (character) from clientwifi
          bufferWifi += c;             // save the HTTP request 1 char at a time
          //DEBUG
          //Serial.print(c);
          if (c == '\n') {  // fin de ligne
            //DEBUG
            //Serial.println(strClientWifiIP);
            // respond to clientwifi only after last line received
            //Serial.println("/REPONSE HTTP");
            REPONSE_HTTP();
            //TempoMilli(5);
            clientwifi.stop();  // close the connection uniquement en HTTP 
            //Serial.println("/HTTP CLIENT.STOP");
            bufferWifi = "";  // finished with request, empty string
          }                   //end if (c == '\n')
        } else {
          //rien à faire puisque pas de caractere reçu
        }  // end if (clientwifi.available())
        //######################################################################
        //TimeMillis01 = millis();
        GESTION_TIMING();
        //Serial.print("Durée GESTION_TIMING & TICLINKY (ms)=");Serial.println(millis()-TimeMillis01);
      }  // end while  (client.connected())
         //Serial.println("/END Client while connected");
    }    // end if (client) Wifi
    ////////////////////////////////////////////////////////////////////////////////////////////
    //ICI A CHAQUE LOOP QU'IL Y AIT UN CLIENT OU PAS ///////////////////////////////////////////
    GESTION_TIMING();
    GESTION_IRQ_POMPE();
  }  // end else if IsInitSystem
}  //END LOOP

// END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP END LOOP
void GESTION_TIMING() {
  //----------------
  GESTION_TICLINKY();
  //----------------
  int delaimicrosecondespour1demiseconde = 495000;  //int delaimicrosecondespour1seconde = 990000;
  if (IsRapidTime) { delaimicrosecondespour1demiseconde = delaimicrosecondespour1demisecondeRapidTime; }
  if (TempoEcoulee(TimeMicrosEachLoop, LastTimeMicrosCompteurSecondes, delaimicrosecondespour1demiseconde)) {
    //ICI TOUTES LES 1/2 secondes écoulées
    LastTimeMicrosCompteurSecondes = TimeMicrosEachLoop;
    EtatLedStatutESP = !EtatLedStatutESP;
    digitalWrite(PinLedStatutESP, EtatLedStatutESP);
    if (DelaiAlarmAppuiBoutonDemisecondes > 0) { DelaiAlarmAppuiBoutonDemisecondes--; }
    if (boolmotifLedRouge1) {  //clignotement led rouge si manque d'eau
      if (boolEtatClignotantLedRouge) {
        digitalWrite(PinX2_LedRouge, HIGH);
      } else {
        digitalWrite(PinX2_LedRouge, LOW);
      }
      boolEtatClignotantLedRouge = !boolEtatClignotantLedRouge;
    }
    //---------------------------------------
   
    GESTION_EMISSION_BIT_VERS_ESPB(); //  1 bit à chaque 1/2 seconde
    //---------------------------------------
    isdemiseconde = !isdemiseconde;
    //--------------------------------------------------------------------------------------------------
    if (isdemiseconde) {
      //ICI 1 FOIS PAR SECONDE
      //Serial.println("============================Tempo 1s écoulée===============================");
      //Serial.print("structDateTimeToday.min = ");Serial.println(structDateTimeToday.min);
      //Serial.print("structDateTimeToday.sec = ");Serial.println(structDateTimeToday.sec);
      //Serial.print("IndexH2 = ");Serial.println(IndexH2);
      //
      if (DelaiProcessAlarmSecondes > 0) { DelaiProcessAlarmSecondes--; }
      CompteurSecondesJour++;
      structDateTimeToday.sec++;
      //Serial.print(">>>");Serial.println(strDateTimeToday + ":" + String2(structDateTimeToday.sec));
      //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
      //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
      if (IsRapidTime) {
        /*
                if ((structDateTimeGMT.month == 11 ) and (structDateTimeGMT.mday == 3)) { 
                        structDateTimeGMT.mday = 28;
                        structDateTimeToday.min = 2;
                }
                
                if ((structDateTimeGMT.month == 12 ) and (structDateTimeGMT.mday == 3)) { 
                        structDateTimeGMT.mday = 29;
                        structDateTimeToday.min = 58;
                }
                if ((structDateTimeGMT.month == 1 ) and (structDateTimeGMT.mday == 3)) { 
                        structDateTimeGMT.mday = 28;
                        structDateTimeToday.min = 2;
                }            
                if ((structDateTimeGMT.month == 2 ) and (structDateTimeGMT.mday == 2)) { 
                        structDateTimeGMT.month = 12;
                        structDateTimeGMT.mday = 28;
                        structDateTimeToday.min = 58;
                }  
                */

        if (structDateTimeToday.sec == 1) {
          structDateTimeToday.sec = 59;
          if (structDateTimeToday.min == 2) { structDateTimeToday.min = 28; }
          if (structDateTimeToday.min == 32) { structDateTimeToday.min = 58; }
          if (structDateTimeToday.hour == 2) { structDateTimeGMT.hour = 4; }   //pour calcul HP 6-22h
          if (structDateTimeToday.hour == 7) { structDateTimeGMT.hour = 20; }  //pour calcul HP 6-22h
        }
      }
      //--------------------------------------------------------------------------
      //ICI 1 SEULE FOIS PAR SECONDE
      //Serial.println(">>>>>chrono mis à jour");
      //Serial.print("strDateTimeToday = ");Serial.println(strDateTimeToday);
      //Serial.print("structDateTimeToday.min = ");Serial.println(structDateTimeToday.min);
      //Serial.print("structDateTimeToday.sec = ");Serial.println(structDateTimeToday.sec);
      //Serial.print("IndexH2 = ");Serial.println(IndexH2);
      //Serial.println("<<<<<<<");
      //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
      //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
      if ((structDateTimeToday.sec == 30) or (IsBesoinResynchro)) {
        GetTimeInternet();  //SYNCHRO 1 FOIS PAR MINUTE à 30s
      }
      if (structDateTimeToday.sec >= 60) {
        //PASSAGE MINUTE SUIVANTE
        structDateTimeToday.sec = 0;
        structDateTimeToday.min++;
        if (structDateTimeToday.min >= 60) {  //heure suivante
          CalcNextHour();                     // N'INCLUS PAS MAJstrDateTimeToday()
        }
        MAJstrDateTimeToday();
        //Serial.print(">>>>>>strDateTimeToday = ");Serial.println(strDateTimeToday);
        //-------------------------------------------------------------------------
        is0h5h = ((IndexH2 >= 0) and (IndexH2 <= 10)) ;
        //-------------------------------------------------------------------------
        if ((structDateTimeToday.min == 29) or (structDateTimeToday.min == 59)) {
          // 1 FOIS A CHAQUE MINUTE 29 ou 59
          strMemoNumTarifH2 = strNumTarifActuel;
          //
        } else if ((structDateTimeToday.min == 0) or (structDateTimeToday.min == 30)) {
          // ICI CHAQUE 1/2 HEURE A CHAQUE MINUTE 0 ou 30
          strMemoH2PZEMpuissanceSolaireMaxH2_W = strPZEMpuissanceSolaireMaxH2_W;
          intPZEMpuissanceSolaireMaxH2_W = 0;
          strPZEMpuissanceSolaireMaxH2_W = "";
          strMemoH2PuissanceLinkyMaxH2_W = strPuissanceLinkyMaxH2_W;
          intPuissanceLinkyMaxH2_W = 0;
          strPuissanceLinkyMaxH2_W = "";
          if (is0h5h) {
            strMemoH2PuissanceLinkyMin05H2_W = strPuissanceLinkyMin05H2_W;
            intPuissanceLinkyMin05H2_W = 9999;
            strPuissanceLinkyMin05H2_W = "";
          } else {
            strMemoH2PuissanceLinkyMin05H2_W = "";
            intPuissanceLinkyMin05H2_W = 9999;
            strPuissanceLinkyMin05H2_W = "";
          }  
          strIndexPZEMkWh_DebutH2New = strIndexPZEMkWh;
          strIndexPZEMkWh_FinH2 = strIndexPZEMkWh;
          strIndexTicEAST_DebutH2New = strIndexTicEAST;
          strIndexTicEAST_FinH2 = strIndexTicEAST;
          strIndexTicEAIT_DebutH2New = strIndexTicEAIT;
          strIndexTicEAIT_FinH2 = strIndexTicEAIT;

          CompteurPbPZEMdanslaDemiHeure = 0;  //raz
          //----------------------------------------------
          if (structDateTimeToday.min == 0) {
            if (structDateTimeToday.hour == 0) {  //0h00mn
              // 1 FOIS PAR JOUR à 0h00mn00s
              //Serial.println("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! 1 FOIS PAR JOUR à 0h00mn00s !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
              CompteurSecondesJour = 0;
              CompteurPbPZEMdansleJour = 0;  //raz
              //
              if (intPZEMpuissanceSolaireMaxToday_W > intPZEMpuissanceSolaireMaxMois_W) {
                intPZEMpuissanceSolaireMaxMois_W = intPZEMpuissanceSolaireMaxToday_W;
              }
              strPZEMpuissanceSolaireMaxJourAcheve_W = strPZEMpuissanceSolaireMaxToday_W;
              strHeurePZEMpuissanceSolaireMaxJourAcheve = strHeurePZEMpuissanceSolaireMaxToday;
              strHeurePZEMpuissanceSolaireMaxToday = " ";
              intPZEMpuissanceSolaireMaxToday_W = 0;
              strPZEMpuissanceSolaireMaxToday_W = "0";
              //Pmax
              if (intPuissanceLinkyMaxToday_W > intPuissanceLinkyMaxMois_W) {
                intPuissanceLinkyMaxMois_W = intPuissanceLinkyMaxToday_W;
              }
              strPuissanceLinkyMaxJourAcheve_W = strPuissanceLinkyMaxToday_W;
              strHeurePuissanceLinkyMaxJourAcheve = strHeurePuissanceLinkyMaxToday;
              strHeurePuissanceLinkyMaxToday = " ";
              intPuissanceLinkyMaxToday_W = 0;
              strPuissanceLinkyMaxToday_W = "0";
              //Pmin
              if (intPuissanceLinkyMin05Today_W < intPuissanceLinkyMin05Mois_W) {
                intPuissanceLinkyMin05Mois_W = intPuissanceLinkyMin05Today_W;
              }
              strPuissanceLinkyMin05JourAcheve_W = strPuissanceLinkyMin05Today_W;
              intPuissanceLinkyMin05Today_W = 9999;
              strPuissanceLinkyMin05Today_W = "";
              //
              //MEMO  TODAY H0
              strIndexPZEMkWh_DebutJourNew = strIndexPZEMkWh;
              strIndexPZEMkWh_FinJour = strIndexPZEMkWh;
              strIndexTicEAST_DebutJourNew = strIndexTicEAST;
              strIndexTicEAST_FinJour = strIndexTicEAST;
              strIndexTicEAIT_DebutJourNew = strIndexTicEAIT;
              strIndexTicEAIT_FinJour = strIndexTicEAIT;
              StockageDebutJour();
              //mise à jour de strSDcapacity
              if (isSDcardOK) { infoSDcapacity(); }
              //------------------------------------
              if (structDateTimeToday.mday == 1) {
                //nouveau mois
                strPZEMpuissanceSolaireMaxMoisAcheve_W = strPZEMpuissanceSolaireMaxMois_W;
                intPZEMpuissanceSolaireMaxMois_W = 0;
                strPuissanceLinkyMaxMoisAcheve_W = strPuissanceLinkyMaxMois_W;
                intPuissanceLinkyMaxMois_W = 0;
                strPuissanceLinkyMin05MoisAcheve_W = strPuissanceLinkyMin05Mois_W;
                intPuissanceLinkyMin05Mois_W = 9999;
                //nouvelles valeurs index
                strIndexPZEMkWh_DebutMoisNew = strIndexPZEMkWh;
                strIndexPZEMkWh_FinMois = strIndexPZEMkWh;
                strIndexTicEAST_DebutMoisNew = strIndexTicEAST;
                strIndexTicEAST_FinMois = strIndexTicEAST;
                strIndexTicEAIT_DebutMoisNew = strIndexTicEAIT;
                strIndexTicEAIT_FinMois = strIndexTicEAIT;
                StockageDebutMois();
                if (structDateTimeToday.month == 1) {
                  //nouvel an
                  strPZEMpuissanceSolaireMaxAnAcheve_W = strPZEMpuissanceSolaireMaxAn_W;
                  intPZEMpuissanceSolaireMaxAn_W = 0;
                  strPuissanceLinkyMaxAnAcheve_W = strPuissanceLinkyMaxAn_W;
                  intPuissanceLinkyMaxAn_W = 0;
                  strPuissanceLinkyMin05AnAcheve_W = strPuissanceLinkyMin05An_W;
                  intPuissanceLinkyMin05An_W = 9999;
                  //nouvelles valeurs index
                  strIndexPZEMkWh_DebutAnNew = strIndexPZEMkWh;
                  strIndexPZEMkWh_FinAn = strIndexPZEMkWh;
                  strIndexTicEAST_DebutAnNew = strIndexTicEAST;
                  strIndexTicEAST_FinAn = strIndexTicEAST;
                  strIndexTicEAIT_DebutAnNew = strIndexTicEAIT;
                  strIndexTicEAIT_FinAn = strIndexTicEAIT;
                  StockageDebutAn();
                }
              }
            } else if (structDateTimeToday.hour == 6) {  //6h00mn
              MemoH6strIndexTicEAST = strIndexTicEAST;
              AjoutStockageDebutJour("@6\r\n" + MemoH6strIndexTicEAST);
            } else if (structDateTimeToday.hour == 22) {  //22h00mn
              MemoH22strIndexTicEAST = strIndexTicEAST;
              AjoutStockageDebutJour("@7\r\n" + MemoH22strIndexTicEAST);
            }
          }  //end  if (structDateTimeToday.min == 0)
        } else if ((structDateTimeToday.min == 31) or (structDateTimeToday.min == 1)) {
          // TOUTES LES 1/2 HEURES A CHAQUE MINUTE 1 ou 31 (le Linky a eu le temps de calculer)
          StockageH2(IndexH2);  //indexH2  de 0 à 47 (23h30)
          strIndexPZEMkWh_DebutH2 = strIndexPZEMkWh_DebutH2New;
          strIndexTicEAST_DebutH2 = strIndexTicEAST_DebutH2New;
          strIndexTicEAIT_DebutH2 = strIndexTicEAIT_DebutH2New;
          //
          if ((structDateTimeToday.hour == 0) and (structDateTimeToday.min == 1)) {
            // 1 FOIS PAR JOUR à 0h01mn00s
            StockageJourAcheve();
            StockageJourDansMois();
            strIndexPZEMkWh_DebutJour = strIndexPZEMkWh_DebutJourNew;
            strIndexTicEAST_DebutJour = strIndexTicEAST_DebutJourNew;
            strIndexTicEAIT_DebutJour = strIndexTicEAIT_DebutJourNew;
            IsCompletJourAcheve = true;
            //
            if (structDateTimeToday.mday == 1) {
              // 1 FOIS LE 1er JOUR DU MOIS Stockage des données mensuelles mois Acheve
              StockageMoisAcheve();
              StockageMoisDansAn();
              strIndexPZEMkWh_DebutMois = strIndexPZEMkWh_DebutMoisNew;
              strIndexTicEAST_DebutMois = strIndexTicEAST_DebutMoisNew;
              strIndexTicEAIT_DebutMois = strIndexTicEAIT_DebutMoisNew;
              IsCompletMoisAcheve = true;
              if (structDateTimeToday.month == 1) {
                // 1 FOIS LE 1er JOUR DU 1er MOIS = NOUVELLE ANNEE
                StockageAnAcheve();
                StockageAnDansSiecle();
                strIndexPZEMkWh_DebutAn = strIndexPZEMkWh_DebutAnNew;
                strIndexTicEAST_DebutAn = strIndexTicEAST_DebutAnNew;
                strIndexTicEAIT_DebutAn = strIndexTicEAIT_DebutAnNew;
                IsCompletAnAcheve = true;
              }
            }
          }  //---------------------------------------------
        } else if ((structDateTimeToday.min == 32) or (structDateTimeToday.min == 2) or (structDateTimeToday.min == 17) or (structDateTimeToday.min == 47)) {
          // 1 FOIS TOUTES LES 1/4 HEURES A CHAQUE MINUTE 2 17 32 47
          CalculNiveauCapteur1();
        }
        //-------------------------------------------------------------------------------------
        //ON EST ENCORE ICI CHAQUE MINUTE à 0 secondes
        if (structDateTimeToday.min == LaMinuteDeConnexionWS) {  // UNE FOIS PAR HEURE à la minute de connexion
          NbHeuresConnexionWS += 1;
          if (NbHeuresConnexionWS == 24) {
            NbHeuresConnexionWS = 0;
            NbJoursConnexionWS += 1;
          }
        }
        if (structDateTimeToday.min == LaMinutePompe) {  // 1 FOIS PAR HEURE à la minute de déclenchement pompe 1
          NbHeuresLastPompe += 1;
        }
        if ((WiFi.status() != WL_CONNECTED) and (IsAvecWifi)) { ESP.restart(); }
        if ((structDateTimeToday.hour == 8) and (structDateTimeToday.min == 3)) {
          //ICI UNE FOIS PAR JOUR A 8h03
          //
        }  // end if (Local_hour==)
           //-------------------------------------------------------------------------------------
      }
      //ICI UNE FOIS PAR SECONDE
      if (Compteur30secondesApresStart > 0) {
        Compteur30secondesApresStart -= 1;
      } else {  //negatif ou nul
        if (Compteur30secondesApresStart == 0) {
          Compteur30secondesApresStart = -1;
          //ICI UNE SEULE FOIS 30 SECONDES APRES SETUP
          Serial.println("ICI UNE SEULE FOIS 30 SECONDES APRES SETUP");
          //boolAutorisationEnvoiSMSparsecurite = true;
          //---------------------------------------
        }
      }
      if (Compteur1minuteApresStart > 0) {
        Compteur1minuteApresStart -= 1;
      } else {  //negatif ou nul
        if (Compteur1minuteApresStart == 0) {
          Compteur1minuteApresStart = -1;
          //ICI UNE SEULE FOIS 1 MINUTE APRES SETUP
          Serial.println("ICI UNE SEULE FOIS 1 MINUTE APRES SETUP");
          //ici le code à exécuter 1 fois après 1 minute
          //---------------------------------------
        }
      }

      ///---------------------------------------------
      //ICI UNE FOIS PAR SECONDE après les traitements
      GESTION_PZEM();
      GESTION_ALARM();
      GESTION_ALIM_ESPB();
      GESTION_FIN_RECEPTION_FROM_ESPB();      
      GESTION_COMMANDE_VERS_ESPB();
      GESTION_PILEENVOI();

      //----------------------------------------------
    }
  }  //end if (TempoEcoulee
}  //END  GESTION_TIMING();
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
void GESTION_PZEM() {

}  //END GESTION_PZEM



// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY

void GESTION_IRQ_LED_LINKY() {

}  //END void GESTION_IRQ_LED_LINKY()



void GESTION_TICLINKY() {

}  //END GESTION_TICLINKY()

// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
void CONNECT_WIFI() {
  EtatLedStatutESP = HIGH;
  digitalWrite(PinLedStatutESP, EtatLedStatutESP);
  // Set WiFi to station mode and disconnect from an AP if it was previously connected.
  WiFi.mode(WIFI_OFF);
  WiFi.disconnect();
  WiFi.mode(WIFI_STA);
  WiFi.enableSTA(true);
  TempoMilli(1000);
  // SCAN-----------------------------------------------------------
  int nbscan = 0;
  int nbssid = 0;
  while (nbssid < 1) {
    unsigned long scantime1 = micros();
    Serial.print("SCAN NETWORKS................ ");
    nbssid = WiFi.scanNetworks();
    nbscan += 1;
    unsigned long scantime2 = micros();
    double scanduree = scantime2 - scantime1;
    Serial.print(scanduree / 1000000);
    Serial.println(" secondes");
    if (nbssid < 1) {
      if (nbscan == 2) {
        Serial.println("2 scans et pas de réseau trouvé -> RESTART");
        TempoMilli(1000);
        EtatLedStatutESP = LOW;
        digitalWrite(PinLedStatutESP, EtatLedStatutESP);
        ESP.restart();
      }
      Serial.println("Aucun réseau trouvé, on attend 10 secondes pour un nouveau scan");
      TempoMilli(10000);
    }
  }
  //AU MOINS UN RESEAU TROUVE------------------------------------------
  AfficheScanSSID(nbssid);
  //CONNEXION AU MEILLEUR POSSIBLE
  //WiFi.mode(WIFI_OFF);
  WiFi.disconnect();
  TempoMilli(1000);
  WiFi.mode(WIFI_STA);
  WiFi.enableSTA(true);
  int numssid = 0;
  int nbssidtentativeconnexion = 0;
  bool connectedtowifi = false;
  while (!connectedtowifi) {
    String NomSSID = WiFi.SSID(numssid);
    Serial.print(NomSSID);
    if (NomSSID.startsWith("DIRECT")) {  //Wifi imprimante
      Serial.println(" ne convient pas (DIRECT/CANON)");
    } else if ((IsOnlyFBGPix8) and (NomSSID != "FBGPix8")) {
      Serial.println(" ne convient pas : FBGPix8");
    } else if ((IsOnlyS23Puce) and (NomSSID != "Galaxy S23 Puce")) {
      Serial.println(" ne convient pas : Galaxy S23 Puce");
    } else if ((WiFi.encryptionType(numssid) != WIFI_AUTH_WPA2_PSK) and (WiFi.encryptionType(numssid) != WIFI_AUTH_WPA_WPA2_PSK)) {  //on ne tente la connection que sur les WPA2
      Serial.println(" ne convient pas : not WPA2");
    } else if (NomSSID.endsWith("EXT2")) {  //on ne tente la connection que sur les WPA2
      Serial.println(" ne convient pas, à revoir");
    } else {  //WPA2 on tente la connexion
      if (NomSSID == "Livebox-C572") {
        Serial.println("Essai connexion Livebox-C572");
        password = "EC1DF2C4A732D9E5A327AAC6C4";
      }
      Serial.print(" Connecting to ...");
      int cptmemessid = 0;
      do {
        int cptsec = 0;
        WiFi.begin(WiFi.SSID(numssid), password);
        do {
          TempoMilli(1000);
          cptsec++;  //on attend de 1 à n secondes
        } while ((WiFi.status() != WL_CONNECTED) and (cptsec < 10));
        cptmemessid++;
        Serial.println(cptmemessid);
      } while ((WiFi.status() != WL_CONNECTED) and (cptmemessid < 3));  //et on essaye n fois
      if (WiFi.status() == WL_CONNECTED) {
        connectedtowifi = true;
      } else {
        Serial.println("Connexion impossible à ce SSID");
      }
    }
    if (!connectedtowifi) {
      //on essaye le ssid suivant
      numssid++;
      if (numssid == nbssid) {  //on a fait le tour de tous les SSID
        EtatLedStatutESP = LOW;
        digitalWrite(PinLedStatutESP, EtatLedStatutESP);
        ESP.restart();
      }
    }
  }  //end while (!connectedtowifi) {
  //on ne peut sortir du while qu'en étant connecté sinon il y a eu Restart dans la boucle
  strSSID = WiFi.SSID(numssid);
  strRSSI = String(WiFi.RSSI(numssid));
  Serial.print("WiFi connected,  IP address ESP = ");
  Serial.println(WiFi.localIP());
  Serial.print("rssi = ");
  Serial.println(strRSSI);
  WiFi.scanDelete();  // Delete the scan result to free memory for code below.

}  //END CONNECT_WIFI()

void AfficheScanSSID(int nbssid) {
  if (nbssid == 0) {
    Serial.println("no networks found");
  } else {
    Serial.print(nbssid);
    Serial.println(" networks found");
    Serial.println("Nr | SSID                             | RSSI | CH | Encryption");
    for (int i = 0; i < nbssid; ++i) {
      // Print SSID and RSSI for each network found
      Serial.printf("%2d", i + 1);
      Serial.print(" | ");
      Serial.printf("%-32.32s", WiFi.SSID(i).c_str());
      Serial.print(" | ");
      Serial.printf("%4d", WiFi.RSSI(i));
      Serial.print(" | ");
      Serial.printf("%2d", WiFi.channel(i));
      Serial.print(" | ");
      switch (WiFi.encryptionType(i)) {
        case WIFI_AUTH_OPEN:
          Serial.print("open");
          break;
        case WIFI_AUTH_WEP:
          Serial.print("WEP");
          break;
        case WIFI_AUTH_WPA_PSK:
          Serial.print("WPA");
          break;
        case WIFI_AUTH_WPA2_PSK:
          Serial.print("WPA2");
          break;
        case WIFI_AUTH_WPA_WPA2_PSK:
          Serial.print("WPA+WPA2");
          break;
        case WIFI_AUTH_WPA2_ENTERPRISE:
          Serial.print("WPA2-EAP");
          break;
        case WIFI_AUTH_WPA3_PSK:
          Serial.print("WPA3");
          break;
        case WIFI_AUTH_WPA2_WPA3_PSK:
          Serial.print("WPA2+WPA3");
          break;
        case WIFI_AUTH_WAPI_PSK:
          Serial.print("WAPI");
          break;
        default:
          Serial.print("unknown");
      }  //end switch
      Serial.println();
      TempoMilli(10);
    }  //end for (int i = 0; i < nbssid; ++i)
  }    //end if (nbssid == 0)
  Serial.println("");
}  //END AfficheScanSSID


// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE

void GetTimeInternet() {  //appelé une fois par heure
  //Serial.println("++++++++++GetTimeInternet++++++++++++++++");
  //------------------------------------------------------
  if (!IsAvecWifi) {
    IsSynchroTimeInternet = false;
  } else {
    if (!getLocalTime(&timeinfo)) {
      //Serial.println("HEURE INTERNET HS");
      IsSynchroTimeInternet = false;
    } else {
      //Serial.print("GMT = ");Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
      //Serial.println("HEURE INTERNET OK");
      IsSynchroTimeInternet = true;
      IsBesoinResynchro = false;
      structDateTimeGMT.year = 1900 + timeinfo.tm_year;
      structDateTimeGMT.month = timeinfo.tm_mon + 1;  //0à11 -> 1à12
      structDateTimeGMT.mday = timeinfo.tm_mday;
      structDateTimeGMT.hour = timeinfo.tm_hour;
      structDateTimeToday.min = timeinfo.tm_min;
      structDateTimeToday.sec = timeinfo.tm_sec;
      structDateTimeGMT.wday = timeinfo.tm_wday;
    }       //endif (!getLocalTime(&timeinfo))
  }    //endif (!IsAvecWifi)
  CalcTimeTodayFromGMT();
  MAJstrDateTimeToday();
  //Serial.println("+++++++++++++++++++++++++++++++++++++++++++");
}  // end GetTimeInternet


//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//
bool TestSDcard() {
  if (!SD.begin()) {
    Serial.println("Card Mount Failed");
    return false;
  }
  uint8_t cardType = SD.cardType();
  if (cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    return false;
  }
  return true;
}  //end TestSDcard

void infoSDcapacity() {
  unsigned long y1 = SD.usedBytes() / (1024 * 1024);
  unsigned long y2 = SD.totalBytes() / (1024 * 1024);
  strSDcapacity = String(y1) + "/" + String(y2) + " Mo";
}




/ WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER

void IdentificationClient() {
  strClientIP = clientwifi.remoteIP().toString();
  strAppelLocal1OuDistant2 = "1";
  NumReponseHTML = 1;
  //DEBUG
  //Serial.print("strClientIP = ");Serial.println(strClientIP);
  if (strClientIP.substring(0, 3) != "192") {
    //appel distant par téléphone
    strClientName = "Phone2";
    strAppelLocal1OuDistant2 = "2";
  } else {
    if (strClientIP == "192.168.1.201") {
      strClientName = "Pixel 8";
    } else if (strClientIP == "192.168.1.205") {
      strClientName = "A41";
    } else if (strClientIP == "192.168.1.202") {
      strClientName = "iPad";
      NumReponseHTML = 2;
    } else if (strClientIP == "192.168.1.206") {
      strClientName = "Asus";
      NumReponseHTML = 2;
    } else if (strClientIP == "192.168.1.254") {  //càd le routeur donc appel distant
      strClientName = "Phone1";
      strAppelLocal1OuDistant2 = "2";
    } else {
      strClientName = "?";
    }
  }
  //Serial.print("strClientName = ");Serial.println(strClientName);
}  //END IdentificationClient


void REPONSE_HTTP() {
  // WebServer send to Client a standard http response header
  clientwifi.println("HTTP/1.1 200 OK");
  clientwifi.println("Content-Type: text/html");
  clientwifi.println("Connection: keep-alive");
  clientwifi.println();
  //=====================================================================================
  if (bufferWifi.indexOf("AJAXGetValeur1") > -1) {
    CptRqAjax += 1;
    if (CptRqAjax > 1000) { CptRqAjax = 1; }
    //Serial.print("CptRqAjax:");Serial.println(CptRqAjax);
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("AJAXRequestCdeONOFF") > -1) {
    //Serial.println(">>>AJAXRequestCdeONOFF");
    EtatLedCommandable = !digitalRead(PinLedCommandable);
    digitalWrite(PinLedCommandable, EtatLedCommandable);  //changement d'état LED
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonSynchroTimeInternet") > -1) {
    GetTimeInternet();
  }
  //----------------------------
  else if (bufferWifi.indexOf("AJAXGraph") > -1) {
    //DEBUG
    //Serial.print(bufferWifi);
    //----------------------------------------------------------------
    if (bufferWifi.indexOf("Today") > -1) {
      intPeriodeGraph = 5;  //5 jour   3 mois   1 an
      structDateTimeGraphJour = structDateTimeToday;
      DeltaJoursGraph = 0;
      structDateTimeGraphMois = structDateTimeToday;
      DeltaMoisGraph = 0;
      structDateTimeGraphAn = structDateTimeToday;
      DeltaAnGraph = 0;
    } else if (bufferWifi.indexOf("Prev") > -1) {
      switch (intPeriodeGraph) {
        case 1:  //an
          structDateTimeGraphAn = PreviousYear(structDateTimeGraphAn);
          DeltaAnGraph -= 1;
          RecupDatasGraph(structDateTimeGraphAn, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
        case 3:  //mois
          structDateTimeGraphMois = PreviousMonth(structDateTimeGraphMois);
          DeltaMoisGraph -= 1;
          RecupDatasGraph(structDateTimeGraphMois, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
        case 5:  //jour
          structDateTimeGraphJour = PreviousDay(structDateTimeGraphJour);
          DeltaJoursGraph -= 1;
          RecupDatasGraph(structDateTimeGraphJour, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
      }
    } else if (bufferWifi.indexOf("Next") > -1) {
      switch (intPeriodeGraph) {
        case 1:  //an
          if (DeltaAnGraph < 0) {
            structDateTimeGraphAn = NextYear(structDateTimeGraphAn);
            DeltaAnGraph += 1;
          }
          RecupDatasGraph(structDateTimeGraphAn, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
        case 3:  //mois
          if (DeltaMoisGraph < 0) {
            structDateTimeGraphMois = NextMonth(structDateTimeGraphMois);
            DeltaMoisGraph += 1;
          }
          RecupDatasGraph(structDateTimeGraphMois, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
        case 5:  //jour
          if (DeltaJoursGraph < 0) {
            structDateTimeGraphJour = NextDay(structDateTimeGraphJour);
            DeltaJoursGraph += 1;
          }
          RecupDatasGraph(structDateTimeGraphJour, intPeriodeGraph, false);
          clientwifi.println(strCourbeAMJ);
          break;
      }
    } else if (bufferWifi.indexOf("NoChange") > -1) {
      //pas de changement de date
    }
    //----------------------------------------------------------------
    //Serial.print("DeltaJoursGraph:");Serial.println(DeltaJoursGraph);
    //Serial.print("DeltaMoisGraph:");Serial.println(DeltaMoisGraph);
    //-------------------------------------------------------------
    if (bufferWifi.indexOf("CourbeJ") > -1) {
      //Serial.println("CourbeJ");
      intPeriodeGraph = 5;  //5 jour   3 mois   1 an
      RecupDatasGraph(structDateTimeGraphJour, intPeriodeGraph, false);
      clientwifi.println(strCourbeAMJ);
      //Serial.println("--------------------");
    } else if (bufferWifi.indexOf("CourbeM") > -1) {
      //Serial.println("CourbeM");
      intPeriodeGraph = 3;  //5 jour   3 mois   1 an
      RecupDatasGraph(structDateTimeGraphMois, intPeriodeGraph, false);
      clientwifi.println(strCourbeAMJ);
      //Serial.println("--------------------");
    } else if (bufferWifi.indexOf("CourbeA") > -1) {
      //Serial.println("CourbeA");
      intPeriodeGraph = 1;  //5 jour   3 mois   1 an
      RecupDatasGraph(structDateTimeGraphAn, intPeriodeGraph, false);
      clientwifi.println(strCourbeAMJ);
      //Serial.println("--------------------");
    } else {
    }
    IsBesoinResynchro = true;
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonSendFichierMoisCourant") > -1) {
    PushClientWifiTextArea("Demande email fichier Mois Courant", true);
    send_email(1);
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonSendFichierMoisPrecedent") > -1) {
    PushClientWifiTextArea("Demande email fichier Mois Precedent", true);
    send_email(2);
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonSendFichierJourCourant") > -1) {
    PushClientWifiTextArea("Demande email fichier Jour Courant", true);
    send_email(3);
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonSendFichierJourPrecedent") > -1) {
    PushClientWifiTextArea("Demande email fichier Jour Precedent", true);
    send_email(4);
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonInfosDebutPeriodes") > -1) {
    EnvoiInfosDebutPeriodes();
  }
  //----------------------------
  else if (bufferWifi.indexOf("TestSMS0") > -1) {
    boolAutorisationEnvoiSMS = true;
    EnvoiSMStest(0);
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("TestSMS1") > -1) {
    boolAutorisationEnvoiSMS = true;
    EnvoiSMStest(1);
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("BlocageSMS") > -1) {
    boolAutorisationEnvoiSMS = !boolAutorisationEnvoiSMS;
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("AJAXRAZIrqPompe") > -1) {  //RAZ compteur pompe
    //Serial.println("RAZ Compteur Pompe");
    CptIRQPompe = -1;
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("AJAXRequestMesureCapteurs") > -1) {  //mesure CAPTEURS 1 et 2
    //Serial.println(digitalRead(PinCapteurEau2)); // sortie 0 ou 1
    CalculNiveauCapteur1();
    //CalculNiveauCapteur2();
    GetValeur1(clientwifi);
  }
  //----------------------------
  else if (bufferWifi.indexOf("JSBoutonRestartESP") > -1) {  //restart ESP111
    Serial.println("RESTART ESP");
    ESP.restart();
  }
  //----------------------------
  else if (bufferWifi.indexOf("AlarmON") > -1) {
    ActivationBoutonAlarm(1);  //1 => ON
  }
  //----------------------------
  else if (bufferWifi.indexOf("AlarmOFF") > -1) {
    ActivationBoutonAlarm(2);  //2 => OFF
  }
  //----------------------------
  else if (bufferWifi.indexOf("AlarmSirene") > -1) {
    //AutorisationSirene = !digitalRead(PinAutorisationSirene); //!!ATTENTION car Sirene active avec PinAutorisationSirene=LOW,
    // digitalWrite(PinAutorisationSirene, !AutorisationSirene);
    //L'activation du relai autorisant ne se fera que lors du déclenchement car sinon 60 mA permanent
    AutorisationSirene = !AutorisationSirene;
    if (AutorisationSirene) {
      PushClientWifiTextArea("Sirène Autorisée", true);
    } else {
      PushClientWifiTextArea("Sirène NON Autorisée", true);
    }
  }
  //----------------------------
  else if (bufferWifi.indexOf("ClearTextArea") > -1) {
    strClientWifiTextArea = "";
  }
  //----------------------------
  else if (bufferWifi.indexOf("ClearMemoireAlarme") > -1) {
    intStatutIntrusion = 0;

  }
  //----------------------------
  else if (bufferWifi.indexOf("ESP113ON") > -1) {
    PushClientWifiTextArea("", true);
    AlimentationESPB(2,0); 
  }
  //----------------------------
  else if (bufferWifi.indexOf("ESP113OFF") > -1) {
    PushClientWifiTextArea("", true);
    AlimentationESPB(0,0);
  }
  //----------------------------
 
 
  //----------------------------
  else if (bufferWifi.indexOf("PAGE1") > -1) {  // 1ere demande du clientwifi HTTP request for web page WebServer envoie TOUTE la page Web qui contient le script Java avec AJAX call
    strcanvasheight = "600";                    //par défaut si pas de valeur spécifiée
    int px = bufferWifi.indexOf("ch=");         //ch=canvasheight par exemple PAGE1&ch=300
    if (px > -1) {
      strcanvasheight = bufferWifi.substring(px + 3, px + 6);
      int intcanvasheight = strcanvasheight.toInt();
      if ((intcanvasheight < 200) or (intcanvasheight > 900)) { strcanvasheight = "250"; }  //valeur par défaut si valeur eronnée
    }
    //Serial.println(px);
    //Serial.println( bufferWifi.substring(px+3,px+6));
    //Serial.println("REPONSE_HTML1() / PAGE1");
    REPONSE_HTML1();
    GetTimeInternet();         //à cause du temps de chargement de la page
    IsBesoinResynchro = true;  // pour synchro une deuxième fois après start
    //----------------------------
    //else if (bufferWifi.indexOf("PAGE2") > -1) {
    //    clientwifi.println(strREPONSE_HTML2);
    //}
    //----------------------------
  } else {  // 1ere demande du clientwifi HTTP request for web page WebServer envoie TOUTE la page Web qui contient le script Java avec AJAX call
            //if (NumReponseHTML == 1) {
            //    Serial.println("REPONSE_HTML1() / NumReponseHTML == 1");
            //    REPONSE_HTML1();
            //} else {
            //    //clientwifi.println(strREPONSE_HTML0); // REPONSE SPECIFIQUE IPAD et ASUS
            //}

  }  //end if
}  //END REPONSE_HTTP


void REPONSE_HTML1() {
  clientwifi.println("<!DOCTYPE html>");
  clientwifi.println("<html lang=\"fr\">");
  clientwifi.println("<head>");
  clientwifi.println("<meta charset=\"UTF-8\">");
  clientwifi.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">");
  clientwifi.println("<title>ESP111 WEBSERVER ESP111 PAGE1</title>");
  clientwifi.println("<script src=\"https:/cdn.jsdelivr.net/npm/chart.js\"></script>");
  clientwifi.println("<script>");
  clientwifi.println("let txtdessinPV=\"data:image/jpeg;base64,/9j/4AAQSkZJRgABAQEAYABgAAD/2wBDAAcFBQYFBAcGBQYIBwcIChELCgkJChUPEAwRGBUaGRgVGBcbHichGx0lHRcYIi4iJSgpKywrGiAvMy8qMicqKyr/2wBDAQcICAoJChQLCxQqHBgcKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKir/wAARCAA0AFYDASIAAhEBAxEB/8QAGwAAAwEBAAMAAAAAAAAAAAAAAAYHBAUBAwj/xAA4EAAABgECAwUEBwkAAAAAAAAAAQIDBAUGBxESFSETFzFBkyJRVGEUFjJCcZGSJCY0RFJVYnKB/8QAFAEBAAAAAAAAAAAAAAAAAAAAAP/EABQRAQAAAAAAAAAAAAAAAAAAAAD/2gAMAwEAAhEDEQA/APpEAAAFjM8zYxOKyamjfffXwttF4mFjvOuen7vu7H8hxLm7rLrWhCLOwaZhVTe5Eo+hrD79dsTUrraRfzIAoSNZZMSc3DkVC0SHPso8zGxWp9x04cfdP/gT5F5T2esDct6W0UKOXsun4GKmeaYmkulpF/MgChJ1llQpDcaXULafePZtB/eGvvQud9vq+9v+AVtVbekm3NJZ1M5l5UV0jcJBl0LcUmLm2LORWlLsoyXFIIzSe25AMGN6lc2viqrGEqG8ot08XmH8RXUC+pW7itu6iwYcfZcJK0oMupCv1cxNhVx5SDIydbJXT8AGsAAAAcjKrlugxedZPGRJYaMy39/kOuJJrfboVHrqI3eybkPEuQoz+4RgOVgumVZkmO88yJC3Jc9xThKMzIyLfoGF3RfE2mHHTZX7CTV9oxvg6h4nArI0SPMbJtltKUkR+4hnvNT8f5NKREmpU6psySRH5gJzgeCVOTZFZpkoM4cZZoQRH7hQO5PFTVxdiv5e0YVdKspo8fr5jlnLS29JdNexmKB3n4ufTmCPzAIOouldJQ4c9PqG1ofbURq6me5Dfhul2L5DicOxdbUp1xBcaiUfiOvlWeYzb4vPhonIWt1o0oTv5jhaWZ7UUmHprrSSltxlZ7bn5AOxY6KY3y2QcBtZSCQZt7qM+pDqaQ3K5uNuV0ncpEBw21EfuGjvPxfxOej5luEvGcirIWr0jlcolwrEtySnw4gFtAAADwtRIbUtXgktzEbrKiPqDqFZz7QlPV8bdppB+HEQoGf3DlLh0yQxxdqaDSjhLfxE3wnUSlx2hSzKhy1yVma3lpR0MwDn3XYmW37B4BR1JwvGcfxV2VFh9m8s+FB/Md09Z6DyhzP0GEfUvPIOWwIsWuiyiQ26SnCUg+pEYBpwvTXH5+Iw37KHxvuJ4jMx3+6rEi/kBxKzVrH6+ojRShTCNpskmRIPxGvvmoNv4Kb+gBvXpVifZL4YOx7HsfuE109xGnnZdc1lvG4yZcPsS89g9981B8FN2/0MTyszGFXarSLxuLJKveRsZcB77gKoWluJ77nALcK2dYPAxinRe4zG7ORDcJai/wAfMdfvloNz2hzP0GM9jqxjllWSIb8KYbb7ZoP2PeAoGNWqLrG4U9B79s0lSvx26gE+0QuXZFPOrXUqJmK6amDWRkfAZ9CAAqL8dmS32chtLiP6VFuQy8lrCLb6BH9MgAAHJKv+3x/TIHJKwvCBH9MgAAHJKv4CP6ZA5LWfAR/TIAAByWs+Aj+mQOSVnwEf0yAAAckq/gI/pkDklX8BH9MgAAe6PAiRDUcWO21xePAki3AAAD//2Q==\";");
  clientwifi.println("let txtdessinCompteur=\"data:image/jpg;base64,/9j/4AAQSkZJRgABAQEAYABgAAD/2wBDAAcFBQYFBAcGBQYIBwcIChELCgkJChUPEAwRGBUaGRgVGBcbHichGx0lHRcYIi4iJSgpKywrGiAvMy8qMicqKyr/2wBDAQcICAoJChQLCxQqHBgcKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKir/wAARCABJAEADASIAAhEBAxEB/8QAHAAAAgIDAQEAAAAAAAAAAAAABgcDBQAECAIB/8QAPRAAAQQBAgMFBQQGCwAAAAAAAQIDBAUGABEHEiETMUFRcRQiIzJhFUJikQg2U3SBoSQzRFJUY3KCssHC/8QAFgEBAQEAAAAAAAAAAAAAAAAAAAEC/8QAFREBAQAAAAAAAAAAAAAAAAAAABH/2gAMAwEAAhEDEQA/AOkda8+wiVcF2ZYyWosZpPMt11YSlI9TrXvbuDjlJJtbV4MxYyOdavE+QA8ST0A0lbWfaZTeQ3butVZWssdtUYwVbR4bXhIlnxPjsdAaP8UZVq2teFUDthFQSDaT3BEiD6hSuqh6aF5fE69D5S/muGV6h3tModk8v05h00WV3Ctietubn05y/mAe7FJLcOP+FtodNh5nRjFx6mgshqHUwmW0jYJRHSP+tUK+p4k5PIWEwLLEcjUOpZjy1RXlfQJX0J0W0/E2sl2aKm/iSsdtl/JFsU8qXT+Bz5VatbbBsYvGii0ooL/krsQlQ9FDYjQFknD+xoatxNalzKMdA3eo7BfO8yn+9HdPUKHlqBuazSgwjNTQqr4cuwds8YsnOxrbKR0ehvf4WR5EdwJ039AoOI18xNyt5uajt6bFGEzpTHhKmL6MMnz2Ox21BBuJnDnsVTKR68ye+ju2lk8h1KOySgblAJ+6kdNh5apoDYvbauTI98XuXyJMgH77UUbIT6bjRdxKrbw5hBs6ejk2zP2TLhLEdaQULdGwJ3Pdqoha4w3by6pDWCSyq4QXII9sb+MkAKJ+nQg9dRL402zdbJnrweWIsWX7E857Y37j3ME8v5kDVJDGXRpGFOKwW0UMbjuNPAOt/GKkBO6evTu8daj8HMHsTtqkYRZhyfd/aaHC43slHaJXynr3+7toC9fFnIG7GbBXgUwSYEcSZLftrfw2zvsr69x1C3xkuXW6txGCyym3QpyEfbG/jJSnmJ+nTr11RWOQ3rec28iRh89h/IawQIkVchoOFSEq3VtzdR18PLUUZrL2ImGNKwa0Jx1h1p4h1v4xW1yAp69OvXroPc9Fdaw4eRCIqHjmZn2O0iqIPskrchqQnbuPMNiRpjcMryXZ405XXCt7alfVAmE96yj5V/7k7HQ2xisxv9G5+mt4qo01mC692aiCptaVFxJ6eI2GvnDicp3iFJfB2bvKCHYrHm6kdmo/x0A1jihAucXLvQwcosYLu/3VOgqRv66fmklmuPvx8yuamMoNLv0t21Q53AT4/wAyN/NSR/PTQw3J4+XYvFtY/uOLTySGT8zLqei0EeBB1FXuhLMM4RQyGaimjG1yKYP6LAbPyj9o4fuoHmdEVq3OeqZLdS+3HmrbIYddRzJQvboSPHSQx5E7Cc3t67JLetmR1Qlyry35FJfRzghtsLJ+Y94SBoLPhLQ2F3nFzmeRzftJ+OtUKI/t8PmH9YWx4IB90Hx66c+kpwwwSc5cs3cObcVWMxlc1fXSZJLkr/MWnuSk778vedOvQUGdzkVvD+9lukBLcB7v+qCB/M6AOG0ZTWdwoqh71ZikVp36LcVz7flq04oWTNxOg4Yh4IaeInXDu/SPDaPMeby5iNttbXCmI5MiWuVyWuyXfyu1jtkdW4yByND8hv8Ax0RfZtibeXUPsqHlRJ0dwSIMxHzR3k9Uq9PAjy0rae2uqfJpk2tghq/Tt9v45zconbf2uKe4kjqQNPTSu4pUUe+zzCobrr0Vbz0kCVGVyOo5WwpJCvofDRRXTZ7TZHTyJVG6ZEqO2pS69Q5JCVgE8hQeu/TbQDgPC+fZWb+VcRElcqZJMtuqX1Q2v7qnB4lI6BPcNQ3+CZEiSHLqljZWhsEN2le97FZIHhzEe6s6rRZWED4KrfiNWcvQMvQG5PL9ArbrqoffRKfBKQPy0DZHxIYalLpcOaTeXpG3I0r4EX8bznckDv279LxUWdf7Nuws8yVO/Ruc4iBHJ/Ftt01aSeHt4rCrIWzsPHqpiI66ilowR2igkkds8eq+7u0GhQ487mNhLqYsxc+G++Hclv09BOWk7iIwf2Y7jt009GGW40dtiOhLbTaQhCEjYJAGwA0McL20N8Lcd7NCUAwG1EJTsNyOp0V6is0vc8kMxOJOCPSnm2WkyJQLjiglI+F5nTC0m/0k/wBR6/8Aff8AydBf8RKmFm0auagZqxUGHI7VZakp2cH8FDqPD1174g1sLM8cjVsDNWKpxh5Linm5KfigDbrsoevrrkXWa1Ga67zWug5Tg7VFEzSPBfbLZVLElJLvKNjzbKB69/rrbsrCqruGMytXkMWc8xVrZLzklBW8oNkbnr3nXHOsT86fXSLXanDMEcL8cBGx+z2uh/0jRRqux79Waz91b/4jVjrKv//Z\";");
  clientwifi.println("let txtdessinMaison=\"data:image/jpeg;base64,/9j/4AAQSkZJRgABAQEAYABgAAD/2wBDAAcFBQYFBAcGBQYIBwcIChELCgkJChUPEAwRGBUaGRgVGBcbHichGx0lHRcYIi4iJSgpKywrGiAvMy8qMicqKyr/2wBDAQcICAoJChQLCxQqHBgcKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKioqKir/wAARCAA9AD8DASIAAhEBAxEB/8QAGwAAAgMBAQEAAAAAAAAAAAAABgcAAQMFBAj/xAA9EAABAwMBBQUCCQ0AAAAAAAABAgMFAAQGEQcSEyFRFBUiMUJicRYXN0FVYZOx0TIzNTZDRFJTVHWDlMH/xAAUAQEAAAAAAAAAAAAAAAAAAAAA/8QAFBEBAAAAAAAAAAAAAAAAAAAAAP/aAAwDAQACEQMRAD8A+kalSoTQUTpQdnGcJxzgRsSx3hP3p3bSyRz09pXRNTOc6GNpZjIljvDIL7w2lmjnp7augFZ4Pg5gVPTE6/3hkV94rm6Vz4evoR0AoKwjOlzlw9DZDbCOyKz/AD9qeQcH8aOoo2B1oPzjBkZOyzfRzxsJ2yO/Z3qORBHpV1SawwfOXZh52CyJnsGR2XJ9hXIPAftEdQaA4qVQNXQUTQdnOcpxtLMbEM9vn77w2lmjnp7auiRWef7QbfE2WrCx4d1OXngtbYrACSfUs/MBWGz/ABS1jHH5eSkWJfIrvxXdyhwL4WvoTp5AUG+DYMqBW7MTr/eGRX3iubpXPh6+hHQCjUDSoBpV0FEUH5zgzeTss30e8bCdsjv2d6jkQR6VdUmjGq0FAEYNnDkxcOwWSM9gyOyGj7CuQeH8xHUGjYK1oK2gYnYzrDF83INRE5aHesb4uBB1HpOvmk1jgO0JGQKehptTNrP2XhfbSsFDwHrQfnFB1JvZ1jGRSipGYjUv3akhBc3yCQPLyoRwiEsMd205BGxDJt7RFg0oN75I1JGp501qXMH8v2Rf25n7xQMaltc7T5Zyfko6CxO5k0R73BcdQ6Bz9xpk0ttmn635tzP6S/5QZnanMWclYMTmIXUeze3CbdLy3QdFGmYKXG138rFhqdO+GqY48qBW7SYq0nNpuIRsm2XrR4O77e8QFcvqonjNmWJw0ii+jopLVy2ClLnEUSARofM1xMy+WLC/833UyKCidKWkTcsW23zIlXDzbQMcyAXFBOvMUyyNaFJ7ZpjGSyypKVsVOXakhCnEuFOoHl5UHf72j/662+1FAOzFxC8szRba0rQZHUKSdQeVe74l8L+j3f8AYV+NEONYfC4lbvMwdr2dL6t9zVRJUfeaAR2vKSj4LqWoJSJdskk6AUe97R4/frb7UV48jxWIyywRZzlt2hltYcQN4ghXXWhv4l8L+j3ft1fjQc/K7q3udsOGG3fbdA4uu4sK05fVTM1oRhdl2LQEuzJxtipF0xrw1qcKt3X30XUH/9k=\";");
  clientwifi.println("let canvasheight = " + strcanvasheight + ";");
  //
  clientwifi.println(strREPONSE_HTML1);
  //
  //PushClientWifiTextArea("clientwifi.remoteIP().toString() = " + clientwifi.remoteIP().toString() , false);
}

void GetValeur1(WiFiClient cl) {  //********************************************************************************************
  Calc_IP_ESP_TO_CONNECT();
  //----------------------------
  String strAffichversion = String(NumESP) + NumVersion;
  //----------------------------
  String strAffichEtatSMS;
  if (boolAutorisationEnvoiSMS) {
    strAffichEtatSMS = "SMS autorisés";
  } else {
    strAffichEtatSMS = "SMS bloqués";
  }

  //----------------------------
  if (EtatLedCommandable == LOW) {
    strEtatLedCommandable = "OFF";
    strColorCDE1 = "black";
    strfontweightCDE1 = "normal";
  } else {
    strEtatLedCommandable = "ON";
    strColorCDE1 = "red";
    strfontweightCDE1 = "bold";
  }
  //----------------------------3
  String strEtatSirene;
  if (AutorisationSirene) {
    strEtatSirene = "Sirène Extérieure EST autorisée";
  } else {
    strEtatSirene = "Sirène Extérieure N'EST PAS autorisée";
  }
  //----------------------------3
  String strEtatESP113;
  if (IsESPBOperationnel) {
    strEtatESP113 = "ESP113 ON";
  } else {
    strEtatESP113 = "";
  }
  //--- PZEM-------------------
  String strAffichEtatPZEM, strAffichInfoPZEM1, strAffichInfoPZEM2, strAffichColorPZEM;
  String strAffichPuissanceSolaireInstant, strAffichPuissanceSolaireMoyenne;
  String strAffichPuissanceActiveLed = " ";
  String strAffichPuissanceInjection = " ";
  String strAffichPuissanceConsoLinky = " ";
  String strAffichPuissanceConsoHome = " ";
  String strAffichPuissanceAutoConso = " ";
  String strAffichPuissanceApparenteConsoLinky = " ";
  String strcouleurfils = "0";
  int intPuissanceSolaireMoyenne;
  int intPuissanceInjection;
  int intPuissanceConsoHome;
  int intPuissanceConsoLinky;
  ////////////////////////////////////////SI SEUL PZEM OK//////////////////////////////////////////////
  if (IsOKPZEM) {
    strAffichEtatPZEM = "";  // ou "PZEM OK" ?
    strAffichInfoPZEM1 = strPZEMpower_W + " w |" + strIndexPZEMkWh + " kWh | " + strPZEMvoltage + " v";
    ;  // ComptagePZEM  W  CumulkWh
    //strAffichInfoPZEM2 = strPZEMcosphi + "cosphi|" + strPZEMfrequency + "Hz|";    // cosphiHz
    strAffichColorPZEM = "white";
    strAffichPuissanceSolaireInstant = strPZEMpower_W + " w";
    if (MemonbSommePuissanceSolaire > 0) {
      intPuissanceSolaireMoyenne = MemoSommePuissanceSolaire / MemonbSommePuissanceSolaire;
      strAffichPuissanceSolaireMoyenne = String(intPuissanceSolaireMoyenne) + " w";
    }
  } else {
    strAffichEtatPZEM = "220v absent";
    strAffichInfoPZEM1 = "220v absent | " + String(CompteurAbsenceVoltagePZEM);
    strAffichColorPZEM = "red";
    strAffichPuissanceSolaireInstant = " ";
    strAffichPuissanceSolaireMoyenne = " ";
  }  //end if (IsOKPZEM)

  ////////////////////////////////////////SI SEUL LINKY OK//////////////////////////////////////////////
  if (isokFirstPulseLed) {
    //puissance solaire moyenne entre 2 pulses LED
    strAffichPuissanceActiveLed = String(PuissanceActiveLed) + " w";
    if (IsInjection) {
      intPuissanceInjection = PuissanceActiveLed;
      intPuissanceConsoLinky = 0;
      strAffichPuissanceInjection = strAffichPuissanceActiveLed;
      strcouleurfils = "1";
    } else {  //ConsoLinky
      intPuissanceInjection = 0;
      intPuissanceConsoLinky = PuissanceActiveLed;
      strAffichPuissanceConsoLinky = strAffichPuissanceActiveLed;
      strAffichPuissanceApparenteConsoLinky = SupprZeroGauche(strPappCONSO5) + " va";
    }  // end if IsInjection
    ////////////////////////////////////////SI PZEM ET LINKY OK//////////////////////////////////////////////
    if (IsOKPZEM) {
      if (IsInjection) {
        strAffichPuissanceAutoConso = String(intPuissanceSolaireMoyenne - intPuissanceInjection) + " w";  //solaire - injection
      } else {                                                                                            //consoLinky
        if (intPuissanceSolaireMoyenne >= 1) {
          strcouleurfils = "2";
          strAffichPuissanceAutoConso = strAffichPuissanceSolaireMoyenne;  //tout le solaire est consommé en local
        } else {
          strcouleurfils = "3";
          //strAffichPuissanceAutoConso = " ";
        }
        intPuissanceConsoHome = intPuissanceSolaireMoyenne + intPuissanceConsoLinky;  //solaire+linky
        strAffichPuissanceConsoHome = String(intPuissanceConsoHome) + " w";
      }
    }  //end if (IsOKPZEM)
  }    //end  if (isokFirstPulseLed)
  //-------------------------------------------------------------------------------------------------------------------
  String strAffichCptIRQPompe, strAffichLocalTimeEtDureePompe;
  if (CptIRQPompe == -1) {
    strAffichCptIRQPompe = "#";
  } else {
    strAffichLocalTimeEtDureePompe = strLocalTimeLastPompe + " (" + String(NbHeuresLastPompe) + " h)";
    strAffichCptIRQPompe = String(CptIRQPompe);
  }
  //-------------------------------------------------------------------------------------------------------------------
  if (!IsInitSystem) {
    strPeriodeTempoRaccourci = "INITIALISATION EN COURS";
    strColorTempo = "red";
  } else {
    strPeriodeTempoRaccourci = " ";
    strColorTempo = "white";
  }
  //-------------------------------------------------------------------------------------------------------------------

  //-------------------------------------------------------------------------------------------------------------------
  String strRetour;
  //éléments de Style
  strRetour += strColorTempo + "$";       // 0 color periode tempo
  strRetour += "normal$";                 //1
  strRetour += strcouleurfils + "$";      // 2 info coloriage fils
  strRetour += strColorCDE1 + "$";        // 3 couleur pour etat cde led
  strRetour += strfontweightCDE1 + "$";   // 4 gras / normal    pour etat cde led
  strRetour += strAffichColorPZEM + "$";  //backcolor pour alerte 220v absent
  strRetour += strColorNiveau1 + "$";
  //------------------
  strRetour += "£";  // SEPARATEUR
  //éléments InnerHTML
  strRetour += strPeriodeTempoRaccourci + "$";                                                                                     // 0 periode tempo
  strRetour += strAffichPuissanceSolaireMoyenne + "$";                                                                             // 1 P solaire MOYENNEE ?
  strRetour += strPZEMpuissanceSolaireMaxToday_W + " w @" + strHeurePZEMpuissanceSolaireMaxToday + "$";                            // 2 P solaire max
  strRetour += strAffichPuissanceInjection + "$";                                                                                  // 3 P injection
  strRetour += strAffichPuissanceAutoConso + "$";                                                                                  // 4 P autoconso
  strRetour += strAffichPuissanceConsoLinky + "$";                                                                                 // 5 P Conso Linky
  strRetour += strAffichPuissanceConsoHome + "$";                                                                                  // 6 P Conso Home
  strRetour += strAffichPuissanceApparenteConsoLinky + "$";                                                                        // 7 P Conso Linky Papp en va
  strRetour += strPuissanceLinkyMaxToday_W + " w @" + strHeurePuissanceLinkyMaxToday + "$";                                        // 8 P Conso Linky max
  strRetour += strAffichEtatPZEM + "$";                                                                                            // 9 à côté du Panneau solaire
  strRetour += strEtatESP113 + "$"; //pid10                                                                                        // 10  état 113                    // 10
  strRetour += strIndexTicCCASN + " w / $";                                                                                        // 11 ccasn change toutes les 1/2 heures
  strRetour += strIndexTicCCAIN + " w$";                                                                                           // 12 ccain change toutes les 1/2 heures
  strRetour += String(CptPulseLed) + "/" + String(CptTic) + "/" + String(CptRqAjax) + "$";                                         //+ "/" + String(CompteurSecondesJour) // 13 compteurs LED/TIC/AJAX/secondes
  strRetour += strAffNiveau1 + "$";                                                                                                // 14 niveau1
  strRetour += strEtatSirene + "$";                                                                                                // 15 sirene autorisée ou pas
  strRetour += strDateTimeTodayMesureCapteur1 + "$";                                                                               // 16 heure derniere mesure niveau1
  strRetour += strAffichCptIRQPompe + "$";                                                                                         // 17 nb déclenchements pompes
  strRetour += strAffichLocalTimeEtDureePompe + "$";                                                                               // 18 heure déclenchement pompe
  strRetour += strStatutIntrusion(intStatutIntrusion) + "$";                                                                       // 19 ETAT ALARME DECLENCHEE = 22aussi
  strRetour += String(CompteurPbPZEMdanslaDemiHeure) + "$";                                                                        // 20 pbH2
  strRetour += String(CompteurPbPZEMdansleJour) + "$";                                                                             // 21 pbJ
  strRetour += strStatutIntrusion(intStatutIntrusion) + "$";                                                                       // 22 statut déclenchement = 19aussi
  strRetour += strSSID + "$";                                                                                                      // 23 BOX
  strRetour += strRSSI + "$";                                                                                                      // 24 rssi
  strRetour += strDateTimeTodayConnexionWS + " (" + String(NbJoursConnexionWS) + "j " + String(NbHeuresConnexionWS) + "h)" + "$";  // 25 heure connexion box & durée
  strRetour += strDateTimeToday + ":" + String2(structDateTimeToday.sec) + "$";                                                    // 26 Today avec secondes
  strRetour += strSDcapacity + "$";                                                                                                // 27 SDcard
  strRetour += strAffichversion + "$";                                                                                             // 28 version
  strRetour += strClientIP + " " + strClientName + "$";                                                                            // 29 IP client et type d'appel
  strRetour += IP_ESP_TO_CONNECT + "$";                                                                                            // 30 IP serveur
  strRetour += strIndexTicEAST + "$";                                                                                              // 31 EAST
  strRetour += strIndexTicEAIT + "$";                                                                                              // 32 EAIT
  strRetour += strAffichInfoPZEM1 + "$";                                                                                           //  33 string1 PZEM
  strRetour += strPhaseProcessAlarm(PhaseProcessAlarm) + "$";                                                                      //  34 infos sur etat alarme
  strRetour += strEtatLedCommandable + "$";                                                                                        //  35 etat cde ON/OFF
  strRetour += "~" + strAffichPuissanceSolaireInstant + "$";                                                                       // 36 en haut à droite
  strRetour += strClientWifiTextArea + "$";                                                                                        // 37 textarea
  strRetour += strAffichEtatSMS + "$";                                                                                             // 38  AffichEtatSMS
  //
  cl.println(strRetour);

}  //end GetValeur1(WiFiClient cl)

/*
void CALCULS_AFFICH() { //TODAY : on affiche les valeurs depuis 0h
    //Serial.println("@@@ CALCULS_AFFICH():");
    //Serial.print("isOKStartDatasToday=");Serial.println(isOKStartDatasToday);
    //Serial.print("IsOKPZEM=");Serial.println(IsOKPZEM);
    if (isOKStartDatasToday and IsOKPZEM) {
        //on connait les valeurs 0h de début du jour
        floatProductionSolaireToday = floatPZEMIndexkWh - TabstrDatasDebutToday[0].toFloat();
    } else {
        //on ne connait pas les valeurs 0h de début du jour => calculs impossibles
        floatProductionSolaireToday = -1;
    }
    strProductionSolaireToday = String(floatProductionSolaireToday);
    //Serial.print("floatPZEMIndexkWh=");Serial.println(floatPZEMIndexkWh);
    //Serial.print("TabstrDatasDebutToday[0].toFloat()=");Serial.println(TabstrDatasDebutToday[0].toFloat());
    //Serial.print("floatProductionSolaireToday=");Serial.println(floatProductionSolaireToday);

}//END CALCULS_AFFICH()

*/
void GESTION_IRQ_POMPE() {

}

// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
String String2(int x) {
  if (x < 10) {
    return "0" + String(x);
  } else {
    return String(x);
  }
}

String String4(int x) {
  if (x < 10) {
    return "000" + String(x);
  } else if (x < 100) {
    return "00" + String(x);
  } else if (x < 1000) {
    return "0" + String(x);
  } else {
    return String(x);
  }
}

String String5(int x) {
  if (x < 10) {
    return "0000" + String(x);
  } else if (x < 100) {
    return "000" + String(x);
  } else if (x < 1000) {
    return "00" + String(x);
  } else if (x < 10000) {
    return "0" + String(x);
  } else {
    return String(x);
  }
}

String SupprZeroGauche(String st) {
  while ((st.startsWith("0")) and (st.length() > 1)) st = st.substring(1, st.length());
  return st;
}  //end SupprZeroGauche

char *ToCharArray(String str) {
  int ArrayLength = str.length() + 1;  //The +1 is for the 0x00h Terminator
  char charTab[ArrayLength];
  str.toCharArray(charTab, ArrayLength);
  return charTab;
}


bool TempoEcoulee(unsigned long timenow, unsigned long timelast, unsigned long duree) {
  unsigned long timeantirebond = timelast + duree;
  if (timeantirebond > timelast) {
    return ((timenow > timeantirebond) or (timenow < timelast));
  } else {
    return ((timenow > timeantirebond) and (timenow < timelast));
  }
}  //end TempoEcoulee


void TempoMilli(int ms) {
  //Tempo em ms sans utiliser delay() qui n'est pas interruptible
  unsigned long millis1 = millis();
  while ((millis() - millis1) < ms) {}
}


String strbool(bool b) {
  if (b) {
    return "true";
  } else {
    return "false";
  }
}

void PushClientWifiTextArea(String strtopush, bool withdate) {  //0 pas de date 1 date sans CR  2 date avec CR
  String strprov = "";
  if (withdate) {
    String strsep = "------- ";
    strprov = LFCR + strsep + strDateTimeToday;
  } 
  if (strtopush != "") { strprov = strprov + LFCR + strtopush; }
  strprov = strClientWifiTextArea + strprov;
  int len = strprov.length();
  if (len > 900) {
    strClientWifiTextArea = strprov.substring(len - 900);
  } else {
    strClientWifiTextArea = strprov;
  }
  Serial.println(strtopush);  
}
