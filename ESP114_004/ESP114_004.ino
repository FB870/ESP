
// PARAMETRAGE DE LA BOX/ROUTEUR (********) AVEC BAUX STATIQUES POUR LES 2 ESP 111 et 113
String IP_ESP_TO_CONNECT = "***********";
String ADRESSE_IP_EXTERNE_ROUZEIX = **********" + NumESP;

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

//
int intGMT_yearOld = 0;
int DayDernierDimancheMars, DayDernierDimancheOctobre;

//======================================================================================
//============ SD CARD =================================================================
bool isSDcardOK;
String strSDcapacity;  //variable mise à jour par appel de la routine infoSDcapacity;
//
//======================================================================================
//=== GENERAL
unsigned long CptLoop1 = 0;
unsigned long CptLoop1Old = 0;
unsigned long DeltaCptLoop1;
bool IsInitSystem = false;
String strClientWifiTextArea = "";
String strcanvasheight;
bool boolEtatClignotantLedRouge = false;

///       ROUTINES D'INTERRUPTIONS
void IRAM_ATTR fonction_IRQLedLinky() {
}
void IRAM_ATTR fonction_IRQPompe() {
}
void IRAM_ATTR fonction_IRQAlarm() {
}
void IRAM_ATTR fonction_IRQPulseInfoFromESPB() {
}
void setup() {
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
  //END INITIALISATION DE L'HEURE
  //-------------EMAIL : permettra de suivre le déroulement sur le moniteur série
  smtp.callback(smtpCallback);  //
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
      //ICI 1 SEULE FOIS PAR SECONDE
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
          CompteurPbPZEMdanslaDemiHeure = 0;  //raz
          //----------------------------------------------
          if (structDateTimeToday.min == 0) {
            if (structDateTimeToday.hour == 0) {  //0h00mn
              // 1 FOIS PAR JOUR à 0h00mn00s
             }
               StockageDebutJour();
              //mise à jour de strSDcapacity
              if (isSDcardOK) { infoSDcapacity(); }
              //------------------------------------
              if (structDateTimeToday.mday == 1) {
                //nouveau mois
           }  //end  if (structDateTimeToday.min == 0)
        } else if ((structDateTimeToday.min == 31) or (structDateTimeToday.min == 1)) {
          // TOUTES LES 1/2 HEURES A CHAQUE MINUTE 1 ou 31 (le Linky a eu le temps de calculer)

          //
          if ((structDateTimeToday.hour == 0) and (structDateTimeToday.min == 1)) {
            // 1 FOIS PAR JOUR à 0h01mn00s
            StockageJourAcheve();
            StockageJourDansMois();

            IsCompletJourAcheve = true;
            //
            if (structDateTimeToday.mday == 1) {
              // 1 FOIS LE 1er JOUR DU MOIS Stockage des données mensuelles mois Acheve
              StockageMoisAcheve();
              StockageMoisDansAn();

              IsCompletMoisAcheve = true;
              if (structDateTimeToday.month == 1) {
                // 1 FOIS LE 1er JOUR DU 1er MOIS = NOUVELLE ANNEE
                StockageAnAcheve();
                StockageAnDansSiecle();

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

  else if (bufferWifi.indexOf("PAGE1") > -1) {  // 1ere demande du clientwifi HTTP request for web page WebServer envoie TOUTE la page Web qui contient le script Java avec AJAX call
    strcanvasheight = "600";                    //par défaut si pas de valeur spécifiée
    int px = bufferWifi.indexOf("ch=");         //ch=canvasheight par exemple PAGE1&ch=300
    if (px > -1) {
      strcanvasheight = bufferWifi.substring(px + 3, px + 6);
      int intcanvasheight = strcanvasheight.toInt();
      if ((intcanvasheight < 200) or (intcanvasheight > 900)) { strcanvasheight = "250"; }  //valeur par défaut si valeur eronnée
    }

    REPONSE_HTML1();
    GetTimeInternet();         //à cause du temps de chargement de la page
    IsBesoinResynchro = true;  // pour synchro une deuxième fois après start

  } else {  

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
  clientwifi.println("<script>");  clientwifi.println("let canvasheight = " + strcanvasheight + ";");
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
  //-------------------------------------------------------------------------------------------------------------------
  String strRetour;
  //éléments de Style
  strRetour += strColorTempo + "$";       // 0 color periode tempo

  cl.println(strRetour);

}  //end GetValeur1(WiFiClient cl)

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
