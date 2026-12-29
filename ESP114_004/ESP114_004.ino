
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

//================================================================================================================================================
//================================================================================================================================================
//================================================================================================================================================
//================================================================================================================================================
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
// REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML REPONSE HTML
//
//https://stackoverflow.com/questions/78348276/how-to-dynamically-stack-and-unstack-bar-chart-with-chart-js
//https://www.llibre.fr/michel/memos/tuto_chartJS.html
//https://www.chartjs.org/docs/latest/samples/bar/stacked.html
//https://www.llibre.fr/michel/memos/tuto_chartJS.html
// PREMIERES LIGNES DU CODE TRANSMISES UNE A UNE A CAUSE DE LA LONGUEUR DES CHAINES DESSIN (PB COMPILATEUR)
//
//const char REPONSE_HTML1B[] = R"=====RAW=====(
//<!DOCTYPE html>
//<html>
//      <head>
//            <meta charset="UTF-8">
//            <meta name="viewport" content="width=device-width, initial-scale=1.0">
//            <title>ESP111 WEBSERVER ESP111 PAGE1</title>
//            <script src="https:/cdn.jsdelivr.net/npm/chart.js"></script>
//            <script>
//               ICI LES DESSINS EN BASE64
//               let txtdessin1=\"data:image/jpeg;base64,/9j/4AAQSkZJRg......
//               let txtdessin2=\"data:image/jpg;base64,/9j/4AAQSkZJRg..............
//               let txtdessin3=\"data:image/jpg;base64,/9j/4AAQSkZJRgABAQEA..............
//               let+ canvasheight = ....
const char strREPONSE_HTML1[] = R"=====RAW=====(
                let FBtab; // différentes catégories séparée par £  :  divers1$divers2$divers3£inner1$inner2
                let FBtabstyle;
                let FBtabinner;
                let GraphZoom = 1;

                function GetData() {
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.onreadystatechange = function() {
                        if (this.readyState == 4) {
                            if (this.status == 200) {
                                text0 = this.responseText;
                                FBtab = text0.split("£");
                                FBtabstyle = FBtab[0].split("$");
                                FBtabinner = FBtab[1].split("$");
                                //----------------------------
                                document.getElementById("pid0").style.color = FBtabstyle[0]; //periode tempo
                                document.getElementById("pid0").style.fontWeight = FBtabstyle[1]; //                               
                                //FBtabstyle[2] = info couleur des fils -> voir switch case ci dessous
                                document.getElementById("pid35").style.color = FBtabstyle[3]; //color etat cde
                                document.getElementById("pid35").style.fontWeight = FBtabstyle[4]; //gras etat cde
                                document.getElementById("pid9").style = "background-color:" + FBtabstyle[5];
                                document.getElementById("pid14").style.color = FBtabstyle[6]; //color niveau1
                             
                                //----------------------------
                                for (let i = 0 ; i < FBtabinner.length-1 ; i++) { //-1 car la chaine envoyée se termine par $
                                    document.getElementById("pid" + i.toString()).innerHTML = FBtabinner[i];  
                                }                                
                                //----------------------------

                                document.getElementById("pidwireB4").style = "background-color:blue";

                                switch (FBtabstyle[2]) {
                                    case "0" : //
                                        document.getElementById("pidwireG1").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG2").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG3").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD1").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD2").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD3").style = "background-color:lightgrey";
                                        document.getElementById("pidwireB4").style = "background-color:lightgrey";
                                        break;
                                    case "1" : //injection+ autoconso
                                        document.getElementById("pidwireG1").style = "background-color:orange";
                                        document.getElementById("pidwireG2").style = "background-color:orange";
                                        document.getElementById("pidwireG3").style = "background-color:orange";
                                        document.getElementById("pidwireD1").style = "background-color:lightblue";
                                        document.getElementById("pidwireD2").style = "background-color:lightblue";
                                        document.getElementById("pidwireD3").style = "background-color:lightblue";
                                        document.getElementById("pidwireB4").style = "background-color:lightgrey";
                                        break;
                                    case "2" : //linky + autoconso
                                        document.getElementById("pidwireG1").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG2").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG3").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD1").style = "background-color:lightblue";
                                        document.getElementById("pidwireD2").style = "background-color:lightblue";
                                        document.getElementById("pidwireD3").style = "background-color:lightblue";
                                        document.getElementById("pidwireB4").style = "background-color:red";
                                        break;
                                    case "3" : //linky seul
                                        document.getElementById("pidwireG1").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG2").style = "background-color:lightgrey";
                                        document.getElementById("pidwireG3").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD1").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD2").style = "background-color:lightgrey";
                                        document.getElementById("pidwireD3").style = "background-color:lightgrey";
                                        document.getElementById("pidwireB4").style = "background-color:red";
                                        break;
                                    default:
                                }
                            }
                        }
                    }
                    request.open("GET", "AJAXGetValeur1" + nocache, true);
                    request.send(null);
                    ////setTimeout('GetData()', 1000); //remplacé dans window.onload par setInterval(GetData, 1000);  // Mise à jour toutes les secondes de GetData
                } //end function GetData

                //************************************************************************************
                //************************************************************************************
                let FBtabX;
                let FBtabG;
                let FBtabdatafin;
                let IndicLine1Bar2 = 0;
                let IndicJour5Mois3An1 = 0;

                function GetDataGraph(strRqAjaxCourbeVoulue) {
                    document.getElementById("pidGraph1").innerHTML = "####-##-##";
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.onreadystatechange = function() {
                        if (this.readyState == 4) {
                            if (this.status == 200) {
                                textG = this.responseText;
                                FBtabX = textG.split("£");
                                FBtabG = FBtabX[0].split("$");
                                FBtabdatafin = FBtabX[1].split("$");
                                //
                                updateChartData();
                                document.getElementById("pidGraph1").innerHTML = FBtabG[0];
                                //
                                document.getElementById("info1").innerHTML = FBtabdatafin[0];  //PicSolaire
                                document.getElementById("info2").innerHTML = FBtabdatafin[1];  //Production
                                document.getElementById("info3").innerHTML = FBtabdatafin[2];  //Injection
                                document.getElementById("info6").innerHTML = FBtabdatafin[3];  //ConsoHome
                                document.getElementById("info5").innerHTML = FBtabdatafin[4];  //ConsoLinky
                                document.getElementById("info4").innerHTML = FBtabdatafin[5];  //AutoConso
                                document.getElementById("info7").innerHTML = FBtabdatafin[6];  //PicLinky
                                document.getElementById("info10").innerHTML = FBtabdatafin[7];  //Min Linky 0h-4h
                                document.getElementById("info8").innerHTML = FBtabdatafin[8];  //Heure PicSolaire
                                document.getElementById("info9").innerHTML = FBtabdatafin[9];  //Heure PicLinky
                                switch (IndicJour5Mois3An1) {
                                    case 0 :
                                        document.getElementById("pidlocal01").innerHTML = " ";
                                        break;
                                    case 1 :
                                        document.getElementById("pidlocal01").innerHTML = "AN :";
                                        break;
                                    case 3 :
                                        document.getElementById("pidlocal01").innerHTML = "MOIS : ";
                                        break;
                                    case 5 :
                                        document.getElementById("pidlocal01").innerHTML = "JOUR :";
                                        break;
                                }
                             }
                        }
                    }
                    request.open("GET", strRqAjaxCourbeVoulue + nocache, true);
                    request.send(null);
                } //end function GetDataGraph() 


                function updateChartData() {                 
                    //*********MISE A JOUR DES VALEURS*****************************************
                    //ORDRE DES COURBES ENVOYEES strCourbeX[1] = FBtabG[1] à strCourbeX[6] = FBtabG[6]
                    //   [1]:pic   [2]:solaire   [3]:injection   [4]:consoHome   [5]:consoLinky   [6]:AutoConso  [7]:AutoProd
                    chart.data.datasets[0].data = FBtabG[1].split(","); //FBtabG[1]= PIC +
                    chart.data.datasets[0].spanGaps = false;
                    chart.data.datasets[1].data = FBtabG[2].split(","); //FBtabG[2]= PROD SOLAIRE +
                    chart.data.datasets[1].spanGaps = false;
                    chart.data.datasets[2].data = FBtabG[3].split(","); //FBtabG[3]= INJECTION +
                    chart.data.datasets[2].spanGaps = false;
                    chart.data.datasets[3].data = FBtabG[5].split(","); //FBtabG[5]= CONSO LINKY -
                    chart.data.datasets[3].spanGaps = false;
                    chart.data.datasets[4].data = FBtabG[4].split(","); //FBtabG[4]= CONSO HOME -
                    chart.data.datasets[4].spanGaps = false;
                    chart.data.datasets[5].data = FBtabG[6].split(",");  //FBtabG[6]= AUTO CONSO -
                    chart.data.datasets[5].spanGaps = false;
                    chart.data.datasets[6].data = FBtabG[7].split(",");  //FBtabG[7]= AUTO PROD +
                    chart.data.datasets[6].spanGaps = false;
                    //
                    chart.update('none');
                }    


                //----------------------------------------------------------
                //----------------------------------------------------------
                var dataset0 = {
                    label: ' ', 
                    data: [],
                    fill: false,
                    borderWidth: 1,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset1 = {
                    label: ' ', 
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset2 = {
                    label: ' ', 
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset3 = {
                    label: ' ',
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset4 = {
                    label: ' ',
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset5 = {
                    label: ' ',
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                var dataset6 = {
                    label: ' ',
                    data: [],
                    fill: false,
                    borderWidth: 1.3,
                    tension: 0.2,
                    pointRadius: 0  // Désactiver les petits ronds
                };
                //----------------------------------------------------------
                //----------------------------------------------------------


                // CONFIGURATION DU GRAPH A L'INITIALISATION
                function initChart() {
                    var ctx = document.getElementById('chart').getContext('2d'); //il faut un <canvas id.....
                    document.getElementById('chart').height = canvasheight;
                    chart = new Chart(ctx, {
                        type: 'line',
                        data: {
                            labels: [],
                            datasets: [dataset0,dataset1,dataset2,dataset3,dataset4,dataset5,dataset6]
                        },
                        options: {
                            plugins: {
                                legend: {
                                    display: true
                                }
                            },    
                            scales: {
                                x: {
                                    display: true,
                                    title: {
                                        display: false,
                                        text: ' '        
                                    },
                                    ticks: {
                                        stepSize: 1  // Espacement entre chaque point
                                    }
                                    
                                },
                                y: {
                                    beginAtZero: true,
                                    min: -3,
                                    max: 3,  
                                    display: true,
                                    title: {
                                            display: false,
                                            text: ' ' 
                                    },
                                    ticks: {
                                        stepSize: 1  // Espacement  entre chaque graduation
                                    }
                                }
                            }//end scales
                        }//end options 
                    });//end chart
                }//end function initChart()

                let strUnit;

                function FormatDataset(numdataset,strLabel,boolHidden,strColor) {
                    chart.data.datasets[numdataset].label = strLabel;
                    chart.data.datasets[numdataset].hidden = boolHidden; ;
                    chart.data.datasets[numdataset].borderColor = strColor;
                    chart.data.datasets[numdataset].backgroundColor = strColor;   
                }

                let colorPic = "#F3D617"  // safran "yellow";
                let colorProdSolaire =  "brown";
                let colorConsoHome = "blue";
                let colorAutoConso = "lightblue";
                //let colorAutoProd = "#AD4F09";
                //let colorAutoProd = "SandyBrown";
                let colorAutoProd = "Sienna";
                //let colorInjection = "gold";
                let colorInjection = "#FFA800"; //Tangerine Mandarine
                let colorConsoLinky = "red";


                function FormatGraph() {                   
                    switch (IndicJour5Mois3An1) {
                        case 1 :
                            //AN
                            strUnit = "(kWh)"; 
                            chart.data.labels = Array.from({length: 14}, (_, i) => i);
                            switch ( GraphZoom ){
                                case 1:
                                    chart.scales.y.options.max = 500;
                                    chart.scales.y.options.min = -500;
                                    chart.scales.y.options.ticks.stepSize = 50;  // Espacement  entre chaque graduation
                                    break;
                                case 2:
                                    chart.scales.y.options.max = 400;
                                    chart.scales.y.options.min = -400;
                                    chart.scales.y.options.ticks.stepSize = 50;  // Espacement  entre chaque graduation
                                    break;
                                case 3:
                                    chart.scales.y.options.max = 300;
                                    chart.scales.y.options.min = -300;
                                    chart.scales.y.options.ticks.stepSize = 50;  // Espacement  entre chaque graduation
                                    break;
                            }
                            if (IndicLine1Bar2 == 1) {
                                //AN line
                                FormatDataset(0 , "" , true , "white");
                                FormatDataset(1 , "ProdSolaire" + strUnit , false , colorProdSolaire);
                                FormatDataset(4 , "ConsoHome" + strUnit , false , colorConsoHome);
                                FormatDataset(5 , "" , true , "white");  //"AutoConso" 
                                FormatDataset(6 , "" , true , "white");  //"AutoProd"
                            } else {
                                //AN bar
                                FormatDataset(0 , "" , true , "white");
                                FormatDataset(1 , "" , true , "white");
                                FormatDataset(4 , "" , true , "white");
                                FormatDataset(5 , "AutoConso" + strUnit , false , colorAutoConso);  //"AutoConso(kW*)" en negatif
                                FormatDataset(6 , "AutoProd" + strUnit , false , colorAutoProd);  //"AutoProd(kW*)" en positif                    
                            }
                            break;
                        case 3 :
                            //MOIS
                            strUnit = "(kWh)"; 
                            chart.data.labels = Array.from({length: 33}, (_, i) => i);
                            switch ( GraphZoom ){
                                case 1:
                                    chart.scales.y.options.max = 20;
                                    chart.scales.y.options.min = -20;
                                    chart.scales.y.options.ticks.stepSize = 4;  // Espacement  entre chaque graduation
                                    break;
                                case 2:
                                    chart.scales.y.options.max = 10;
                                    chart.scales.y.options.min = -10;
                                    chart.scales.y.options.ticks.stepSize = 2;  // Espacement  entre chaque graduation
                                    break;
                                case 3:
                                    chart.scales.y.options.max = 5;
                                    chart.scales.y.options.min = -5;
                                    chart.scales.y.options.ticks.stepSize =1;  // Espacement  entre chaque graduation
                                    break;
                            }
                            if (IndicLine1Bar2 == 1) {
                                //MOIS line
                                FormatDataset(0 , "" , true , "white");
                                FormatDataset(1 , "ProdSolaire" + strUnit , false , colorProdSolaire);
                                FormatDataset(4 , "ConsoHome" + strUnit , false , colorConsoHome);
                                FormatDataset(5 , "" , true , "white");  //"AutoConso" 
                                FormatDataset(6 , "" , true , "white");  //"AutoProd"
                            } else {
                                //MOIS bar
                                FormatDataset(0 , "" , true , "white");
                                FormatDataset(1 , "" , true , "white");
                                FormatDataset(4 , "" , true , "white");
                                FormatDataset(5 , "AutoConso" + strUnit , false , colorAutoConso);  //"AutoConso(kW*)" en negatif
                                FormatDataset(6 , "AutoProd" + strUnit , false , colorAutoProd);  //"AutoProd(kW*)" en positif                    
                            }
                            break;
                        case 5 :
                            //JOUR
                            strUnit = "(kW*)"; 
                            chart.data.labels = Array.from({length: 49}, (_, i) => i/2); //  0 à 48 
                            switch ( GraphZoom ){
                                case 1:
                                    chart.scales.y.options.max = 3;
                                    chart.scales.y.options.min = -3;
                                    chart.scales.y.options.ticks.stepSize = 0.5;  // Espacement  entre chaque graduation
                                    break;
                                case 2:
                                    chart.scales.y.options.max = 1;
                                    chart.scales.y.options.min = -1;
                                    chart.scales.y.options.ticks.stepSize = 0.2;  // Espacement  entre chaque graduation
                                    break;
                                case 3:
                                    chart.scales.y.options.max = 0.5;
                                    chart.scales.y.options.min = -0.5;
                                    chart.scales.y.options.ticks.stepSize = 0.1;  // Espacement  entre chaque graduation
                                    break;
                            }
                            if (IndicLine1Bar2 == 1) {
                                //JOUR line
                                FormatDataset(0 , "PicH2(kW)" , false , colorPic);
                                FormatDataset(1 , "ProdSolaire" + strUnit , false , colorProdSolaire);
                                FormatDataset(4 , "ConsoHome" + strUnit , false , colorConsoHome);
                                FormatDataset(5 , "" , true , "white");  //"AutoConso(kW*)";
                                FormatDataset(6 , "" , true , "white");  //"AutoProd(kW*)";
                            } else {
                                //JOUR bar
                                FormatDataset(0 , "" , true , "white");
                                FormatDataset(1 , "" , true , "white");
                                FormatDataset(4 , "" , true , "white");
                                FormatDataset(5 , "AutoConso" + strUnit , false , colorAutoConso);  //"AutoConso(kW*)" en negatif
                                FormatDataset(6 , "AutoProd" + strUnit , false , colorAutoProd);  //"AutoProd(kW*)" en positif                      
                            }
                            break;
                    } //end switch
                    //--------------------------------------------------
                    if ( IndicLine1Bar2 == 1) {
                        //line
                        chart.scales.x.options.stacked = false; 
                        chart.scales.y.options.stacked = false; 
                        chart.config.type = "line";
                        document.getElementById("bt01").innerHTML = "Bar"; //pour revenir en bar                     
                    } else {
                        chart.scales.x.options.stacked = true; 
                        chart.scales.y.options.stacked = true; 
                        chart.config.type = "bar";                     
                        document.getElementById("bt01").innerHTML = "Line"; //pour revenir en line 
                    }                    
                    //--------------------------------------------------
                    //PARTIE COMMUNE JourMoisAn et LineBar
                    FormatDataset(2 , "Injection" + strUnit , false , colorInjection);
                    FormatDataset(3 , "ConsoLinky" + strUnit , false , colorConsoLinky);
                    //------------------------------------------------------ 
                } //end function FormatGraph();


                //************************************************************************************
                //************************************************************************************
                window.onload = function() {
                    //alert("0");	
                    document.getElementById("pid901").src = txtdessinPV;
	                document.getElementById("pid902").src = txtdessinCompteur;
	                document.getElementById("pid903").src = txtdessinMaison;
                    initChart(); 
                    IndicLine1Bar2 = 1;
                    IndicJour5Mois3An1 = 5;
                    FormatGraph();
                    GetDataGraph('AJAXGraphCourbeJ_NoChange');//implique chart.update
                    setInterval(GetData, 1000);  // Mise à jour toutes les secondes de GetData
                };   //end window.onload = function() 

                //************************************************************************************
                function JSBoutonZoomPlus() {
                    if ( GraphZoom <= 3) {
                        GraphZoom ++;                       
                    }
                    FormatGraph();
                    chart.update('none');  
                }                
                function JSBoutonZoomMoins() {
                    if ( GraphZoom > 1) {
                        GraphZoom --;                       
                    }
                    FormatGraph();
                    chart.update('none'); 
                }
                function JSBoutonChangeLineBar() {
                    if ( IndicLine1Bar2 == 1) {
                        IndicLine1Bar2 = 2;
                        document.getElementById("bt01").innerHTML = "Line";                        
                    } else {
                        IndicLine1Bar2 = 1;
                        document.getElementById("bt01").innerHTML = "BarG";                        
                    }
                    FormatGraph();
                    chart.update('none');  //'none' pour éviter l'animation
                }
                function JSBoutonYear() {
                    IndicLine1Bar2 = 2;
                    IndicJour5Mois3An1 = 1;
                    FormatGraph();
                    GetDataGraph('AJAXGraphCourbeA_NoChange'); //implique chart.update
                }
                function JSBoutonMonth() {
                    IndicLine1Bar2 = 2;
                    IndicJour5Mois3An1 = 3;
                    FormatGraph();
                    GetDataGraph('AJAXGraphCourbeM_NoChange'); //implique chart.update
                }
                function JSBoutonToday() {
                    IndicJour5Mois3An1 = 5;
                    FormatGraph();
                    GetDataGraph('AJAXGraphCourbeJToday'); //implique chart.update                    
                }

                function JSRequestCdeONOFF() { 
                    beep1();
                    FBtabinner[41] = "###";
                    document.getElementById("pid35").innerHTML = "###"; 
                    nocache = "&nocache="+ Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "AJAXRequestCdeONOFF" + nocache, true);
                    request.send(null);
                }   
                function JSRAZIrqPompe() {
                    document.getElementById("pid17").innerHTML = "###"; 
                    document.getElementById("pid18").innerHTML = "###"; 
                    nocache = "&nocache="+ Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "AJAXRAZIrqPompe" + nocache, true);
                    request.send(null);
                }  
                function JSRequestMesureCapteurs() {  
                    document.getElementById("pid14").innerHTML = "###";
                    document.getElementById("pid16").innerHTML = "###";
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "AJAXRequestMesureCapteurs" + nocache, true);
                    request.send(null);
                }  
                function beep2() {
                    var snd = new Audio("storage/emulated/0/Ringtones/song.mp3");
                    snd.play();
                }
                function beep1() {
                } 
                function JSBoutonSendFichierMoisCourant() {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBoutonSendFichierMoisCourant" + nocache, true);
                    request.send(null);   
                }  
                function JSBoutonSendFichierMoisPrecedent() {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBoutonSendFichierMoisPrecedent" + nocache, true);
                    request.send(null);   
                }  
                function JSBoutonSendFichierJourCourant() {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBoutonSendFichierJourCourant" + nocache, true);
                    request.send(null);   
                }  
                function JSBoutonSendFichierJourPrecedent() {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBoutonSendFichierJourPrecedent" + nocache, true);
                    request.send(null);   
                }  
                function JSBoutonInfosDebutPeriodes() {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBoutonInfosDebutPeriodes" + nocache, true);
                    request.send(null);   
                }                                   
                function JSBoutonTempoJour() {  
                    //document.location.replace('http://192.168.1.114/PAGE2'); //pas d'historique donc bouton back non utilisable
                    //sinon :
                    //window.location.href = 'http://' + FBtabinner[30] + '/PAGE2';  //permet le bouton < du smartphone
                }  
 
                function JSBouton(strcde) {  
                    nocache = "&nocache=" + Math.random() * 1000000;
                    var request = new XMLHttpRequest();
                    request.open("GET", "JSBouton" + strcde + nocache, true);
                    request.send(null); 
                }  

            </script>

            <style>
                .style1 {color:#0000FF}
                .style2 {color:#FF0000}
                p {font-size: 1rem; line-height: 1.2; font-weight: bold;text-size-adjust: none;}
                .classtxt0 {font-size: 1rem; line-height: 1; font-weight: bold;text-size-adjust: none;color: white;}
                .classtxt1 {font-size: 1.3rem; line-height: 1.2; font-weight: bold;text-size-adjust: none;}
                .classtxt1rouge {font-size: 1.3rem; line-height: 1.2; font-weight: bold;text-size-adjust: none;color : red;}

                .classtxt2 {font-size: 1.3rem; line-height: 1.2; font-weight: normal;text-size-adjust: none;}

                .classtxtcpt {font-size: 1.2rem; line-height: 1.2; font-weight: normal;text-size-adjust: none;}

                .classbutton1vert { background-color: #4CAF50; border: none; color: white; padding: 8px 8px 8px 8px;
                            text-decoration: none; font-size: 1.0rem; margin: 3px; cursor: pointer;}
                .classbutton2noir { background-color: #555555; border: none; color: white; padding: 7px 8px 2px 8px;
                            text-decoration: none; font-size: 0.8rem; margin: 2px; cursor: pointer;}

                .container {
                    display: flex;
                    align-items: center;
                    justify-content: center;
                    border-collapse: sepatare;
                }

                .txtbold {
                    font-weight:bold;
                }
            </style>
        </head>

        <body> 

            <table Border="0" Cellspacing="0" Cellpadding="0" align="center" style="font-family:Arial;font-size:24px;">
            <tr height=1>
                <td width = 110  ></td>
                <td width = 30  ></td>
                <td width = 20  ></td>
                <td width = 5  ></td>
                <td width = 10  ></td>
                <td width = 5  ></td>
                <td width = 20  ></td>
                <td width = 30  ></td>
                <td width = 110  ></td>
            </tr>
            <tr >
                <td id="pid10" COLSPAN="2" align="left" style="font-size:18px;"> </td>
                <td id="pid1" align="center" COLSPAN="5"></td>
                <td id="pid36" align="center" style="font-style:italic;" COLSPAN="2">#</td>
            </tr>
            <tr height=50>
                <td id="pid9" COLSPAN="2" align="left" style="font-weight:bold;"></td>
                <td COLSPAN="5" align="center"><div class="container"> <img id="pid901" src=""> </div></td>
                <td id="pid2" COLSPAN="2" style="font-size:18px;"></td>
            </tr>
            <tr height=80> 
                <td id="pid3" COLSPAN="2" align="right"></td>
                <td ></td>
                <td id="pidwireG1" style="background-color:black" ></td>
                <td ></td>
                <td id="pidwireD1" style="background-color:black"></td>
                <td ></td>
                <td id="pid4" COLSPAN="2" align="left"></td>
            </tr>
            <tr height=15>
                <td ROWSPAN="5" align="center"><div class="container"> <img id="pid902" src=""> </div></td>
                <td ></td>
                <td ></td>
                <td id="pidwireG2" style="background-color:black" ></td>
                <td ></td>
                <td id="pidwireD2" style="background-color:black"></td>
                <td ></td>
                <td ></td>
                <td ROWSPAN="5" align="center"><div class="container"> <img id="pid903" src=""> </div></td>
            </tr>
            <tr height=7>
                <td COLSPAN="3" id="pidwireG3" style="background-color:black"></td>
                <td ></td>
                <td COLSPAN="3" id="pidwireD3" style="background-color:black"></td>
            </tr>
            <tr height=15>
                <td ></td>
                <td ></td>
                <td ></td>
                <td ></td>
                <td ></td>
                <td ></td>
                <td ></td>
            </tr>
            <tr height=7>
                <td COLSPAN="7" id="pidwireB4" align="left" style="background-color:black"></td>
            </tr>
            <tr height=15>
                <td COLSPAN="3" id="FBpid803" ></td>
                <td ></td>
                <td ></td>
                <td ></td>
                <td ></td>
            </tr>
            <tr height=30> 
                <td id="pid5" align="center"> </td>
                <td id="pid0" COLSPAN="7" align="center"></td>
                <td id="pid6"  align="center"> </td>
            </tr>
            <tr height=20> 
                <td id="pid7" align="center" style="font-size:18px;"> </td>
                <td id="pid8" COLSPAN="7" align="left" style="font-size:18px;"> </td>
                <td align="left" style="font-size:18px;"> </td>
            </tr>
            <tr height=9>
                <td COLSPAN="9" align="left"> </td>
            </tr>
           </table>


            <span class="classtxtcpt">  
                LED/TIC/AJAX : <span id="pid13"> </span><br/>
                <span id="pid26">#</span> <br/> 
                <span class="classtxt1rouge"> <span id="pid19"> </span></span><br/>
                <span class="classtxt1">Niveau1 : <span id="pid14"></span><br/></span>
                <span class="classtxtcpt"> <span id="pid16"> </span></span> 
                <button class="classbutton2noir" onclick="JSRequestMesureCapteurs()"> mesure CAPTEUR </button><br/>

                <canvas id="chart" width="800" height="600"></canvas>  


                <button class="classbutton1vert" onclick="JSBoutonZoomMoins()">Zoom -</button>
                <span class="classtxt0">-</span>  
                <button class="classbutton1vert" onclick="JSBoutonZoomPlus()">Zoom +</button>
                <span class="classtxt0">-</span>            
                <button class="classbutton1vert" onclick="JSBoutonChangeLineBar()"> <span id="bt01">Bar</span></button>
                <span class="classtxt0">-</span>
                <button class="classbutton1vert" onclick="JSBoutonToday()"> J </button>  
                <span class="classtxt0">-</span>  
                <button class="classbutton1vert" onclick="JSBoutonMonth()">M</button>
                <span class="classtxt0">-</span>  
                <button class="classbutton1vert" onclick="JSBoutonYear()">A</button>
                <br/>
                <span id="pidlocal01"> </span>
                <span class="classtxt0">----</span> 
                <button class="classbutton1vert" onclick="GetDataGraph('AJAXGraphCourbePrev')"> &lt </button> 
                <span class="classtxtcpt"><span id="pidGraph1">#</span></span>
                <button class="classbutton1vert" onclick="GetDataGraph('AJAXGraphCourbeNext')"> &gt </button>
                <br/>
                 * Production Solaire : <span id="info2">kWhSolaire</span> kWh<br/>
                 ** Injection : <span id="info3">kWhInjection</span> kWh<br/>
                 ** AutoConso : <span id="info4">kWhAutoConso</span> kWh<br/>
                 *** ConsoLinky : <span id="info5">kWhConsoLinky</span> kWh<br/>
                 *** ConsoHome : <span id="info6">kWhConsoHome</span> kWh<br/>
                 * Pic Solaire : <span id="info1">kWPicSolaire</span> kW (<span id="info8"></span>)<br/>
                 * Pic Linky : <span id="info7">kWPicLinky</span> kW (<span id="info9"></span>)<br/>
                 * Min Linky (0h-4h) : <span id="info10">kWPicLinky</span> kW <br/>
                <br/>

                <button class="classbutton2noir" onclick="JSRequestCdeONOFF()"> CDE ON/OFF </button>
                 <span id="pid35"> </span><br/>
                <br/>

                <span class="classtxtcpt">
                    Pompe nb D&eacuteclenchements : <span id="pid17"></span>  
                    <button class="classbutton2noir" onclick="JSRAZIrqPompe()"> RAZ </button><br/> 
                    @ <span id="pid18"> </span> 
                </span>

                <br/>
                PZEM : <span id="pid33"> </span><br/>
                PbH2: <span id="pid20"> </span> <span> / </span> 
                PbJ: <span id="pid21"> </span><br/>     

                <br/>

                <span class="classtxtcpt">
                <span id="pid23"> </span> <span> rssi=</span> <span id="pid24"> </span><br/>
                @ <span id="pid25"> </span><br/>
                SDcard : <span id="pid27"> </span><br/> 
                Version : <span id="pid28">version</span><br/>
                IPclient : <span id="pid29">remoteIP</span><br/>
                IPESPserveur : <span id="pid30">adrESP</span><br/>
                EAST : <span id="pid31"> </span><br/>
                EAIT : <span id="pid32"> </span><br/>
                ccasn : <span id="pid11"></span> 
                ccain : <span id="pid12"></span><br/>                 

            </span>  

            <p class="classtxt1">  
                (*) : kW moyen produit ou consommé sur la demi-heure écoulée (en kWh : kW/2)
            </p>    
 
                       
            <span class="classtxtcpt"> 
            <span id="pid38"> </span><br/>  
            <span id="pid34"> </span><br/>  
            <span id="pid15">#</span><br/></span> 

            <span class="classtxt1rouge"><span id="pid22">#</span></span><br/>  
            <button class="classbutton1vert" onclick="JSBouton('AlarmON')"> ALARM ON </button>
            <span class="classtxt0">---</span>
            <button class="classbutton1vert" onclick="JSBouton('AlarmOFF')"> ALARM OFF </button>
            <span class="classtxt0">---</span>
            <button class="classbutton1vert" onclick="JSBouton('AlarmSirene')">Statut Sir&egravene</button> 
            <br/>

            <textarea id="pid37" rows="35" cols="45"> </textarea>
            <br/>

            <button class="classbutton1vert" onclick="JSBouton('ClearTextArea')">ClearText</button> 
            <span class="classtxt0">---</span>    
            <button class="classbutton1vert" onclick="JSBouton('ClearMemoireAlarme')">ClearMemoAlarme</button> 
            <br/> <br/> 
            <button class="classbutton1vert" onclick="JSBouton('BlocageSMS')"> Blocage SMS on/off</button>
            <br/><br/><br/>    

            <span class="classtxt0">------</span>    


            <p class="classtxt1">  
                <button class="classbutton1vert" onclick="JSBoutonSendFichierMoisCourant()"> Envoi Fichier Mois Courant </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBoutonSendFichierMoisPrecedent()"> Envoi Fichier Mois Precedent </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBoutonSendFichierJourCourant()"> Envoi Fichier Jour Courant </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBoutonSendFichierJourPrecedent()"> Envoi Fichier Jour Precedent </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBoutonInfosDebutPeriodes()"> Affiche Infos Debut Periode </button><br/><br/>

                <button class="classbutton1vert" onclick="JSBouton('TestSMS0')"> Autorisation et Test SMS 0 </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBouton('TestSMS1')"> Autorisation et Test SMS 1 </button><br/><br/>
                <button class="classbutton1vert" onclick="JSBouton('RestartESP')"> Restart ME (ESP111-new scan WiFi) </button><br/><br/>

                <button class="classbutton1vert" onclick="JSBouton('ESP113ON')"> ESP113 ON </button>
                <span class="classtxt0">-</span> 
                <button class="classbutton1vert" onclick="JSBouton('ESP113OFF')"> ESP113 OFF </button>               
                <span class="classtxt0">-</span> 
                <span class="classtxtcpt"> <span id="pid12"> </span></span> 
                <br/><br/>

                <b
                <br/><br/>
           </p>




</html>
)=====RAW=====";


// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
// FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1 FIN REPONSE HTML1
/*
const char strREPONSE_HTML2[] = R"=====RAW=====(
    <!DOCTYPE html>
    <html>
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>ESP111 WEBSERVER ESP111 PAGE2</title>
                //************************************************************************************
                //************************************************************************************
                function JSBoutonBack() {  
                    //document.location.replace('http://192.168.1.114/PAGE1'); //pas d'historique donc bouton back non utilisable
                    //sinon :
                    window.location.href = 'http://' + FBtabG[6] + '/PAGE1';  
                }  
    </html>
)=====RAW=====";
*/
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2
// FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2  FIN REPONSE HTML PAGE 2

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
//============ PZEM ====================================================================
PZEM004Tv30 pzem(Serial1, PinRX1, PinTX1);
String strPZEMvoltage, strPZEMcurrent, strPZEMpower_W, strPZEMfrequency, strPZEMcosphi;
String strIndexPZEMkWh;
int intPZEMpower_W;

//*****
int intPZEMpuissanceSolaireMaxToday_W = 0;
String strPZEMpuissanceSolaireMaxToday_W;
String strHeurePZEMpuissanceSolaireMaxToday = " ";
int intReinitPZEMpuissanceSolaireMaxToday_W = 0;

int intPZEMpuissanceSolaireMaxH2_W = 0;
String strPZEMpuissanceSolaireMaxH2_W;
String strMemoH2PZEMpuissanceSolaireMaxH2_W;

float floatPZEMpuissanceSolaireMaxJourAcheve_KW;
String strPZEMpuissanceSolaireMaxJourAcheve_KW;
String strPZEMpuissanceSolaireMaxJourAcheve_W;
String strHeurePZEMpuissanceSolaireMaxJourAcheve;


int intPZEMpuissanceSolaireMaxMois_W = 0;
String strPZEMpuissanceSolaireMaxMois_W;

float floatPZEMpuissanceSolaireMaxMoisAcheve_KW;
String strPZEMpuissanceSolaireMaxMoisAcheve_KW;
String strPZEMpuissanceSolaireMaxMoisAcheve_W;

int intPZEMpuissanceSolaireMaxAn_W = 0;
String strPZEMpuissanceSolaireMaxAn_W;

float floatPZEMpuissanceSolaireMaxAnAcheve_KW;
String strPZEMpuissanceSolaireMaxAnAcheve_KW;
String strPZEMpuissanceSolaireMaxAnAcheve_W;
//******

bool IsOKPZEM = false;
bool is1erPbPZEM = true;
int CompteurAbsenceVoltagePZEM = 0;
float floatPZEMIndexkWh;
unsigned long CompteurPbPZEMdanslaDemiHeure = 0;
unsigned long CompteurPbPZEMdansleJour = 0;

unsigned long SommePuissanceSolaire = 0;
unsigned long MemoSommePuissanceSolaire;
int nbSommePuissanceSolaire = 0;
int MemonbSommePuissanceSolaire;


//======================================================================================
//========================= LINKY ======================================================
bool isokForNewIRQLedLinky = true;
bool isokFirstPulseLed = false;
bool isIRQLedLinkyTraitementEnCours = false;
unsigned long TimeStartIRQLedLinky;
unsigned long LastTimeStartIRQLedLinky = 0;
int PuissanceActiveLed;
int CptPulseLed = 0;
int NumEASF = -1;
const String strNumTarifHorsTempo = "6";
//-------------------------------------
//OLD TEMPO String strIndexTICLinky[11] = {"0","0","0","0","0","0","0","0","0"}; //{"numtarif","EASF01","EASF02","EASF03","EASF04","EASF05","EASF06","EAST","EAIT", "CCASN1", "CCAIN1"};
int CptTic = 0;
String MsgTic = "";
String strPappCONSO5;
String strPappINJ5;
String strPeriodeTempo = "XXXX";
String strPeriodeTempoRaccourci = "XXXX";
String strPeriodeTempoOld;
bool IsInjection;
bool IsStatusTicLinkyOk = false;
String strColorTempo = "black";
String strNumTarifActuel = "0";
String strMemoNumTarifH2 = "0";

String strIndexTicEAST, strIndexTicEAIT;
String strIndexTicCCASN, strIndexTicCCAIN;
String MemoH6strIndexTicEAST, MemoH22strIndexTicEAST;
String MemoH6strIndexTicEASTJourAcheve, MemoH22strIndexTicEASTJourAcheve;

String strIndexPZEMkWh_DebutH2New, strIndexPZEMkWh_DebutH2, strIndexPZEMkWh_FinH2;
String strIndexTicEAST_DebutH2New, strIndexTicEAST_DebutH2, strIndexTicEAST_FinH2;
String strIndexTicEAIT_DebutH2New, strIndexTicEAIT_DebutH2, strIndexTicEAIT_FinH2;

String strIndexPZEMkWh_DebutJourNew, strIndexPZEMkWh_DebutJour, strIndexPZEMkWh_FinJour;
String strIndexTicEAST_DebutJourNew, strIndexTicEAST_DebutJour, strIndexTicEAST_FinJour;
String strIndexTicEAIT_DebutJourNew, strIndexTicEAIT_DebutJour, strIndexTicEAIT_FinJour;

String strIndexPZEMkWh_DebutMoisNew, strIndexPZEMkWh_DebutMois, strIndexPZEMkWh_FinMois;
String strIndexTicEAST_DebutMoisNew, strIndexTicEAST_DebutMois, strIndexTicEAST_FinMois;
String strIndexTicEAIT_DebutMoisNew, strIndexTicEAIT_DebutMois, strIndexTicEAIT_FinMois;

String strIndexPZEMkWh_DebutAnNew, strIndexPZEMkWh_DebutAn, strIndexPZEMkWh_FinAn;
String strIndexTicEAST_DebutAnNew, strIndexTicEAST_DebutAn, strIndexTicEAST_FinAn;
String strIndexTicEAIT_DebutAnNew, strIndexTicEAIT_DebutAn, strIndexTicEAIT_FinAn;


//*****
int intPuissanceLinkyMaxToday_W = 0;
String strPuissanceLinkyMaxToday_W;
String strHeurePuissanceLinkyMaxToday = " ";
int intReinitPuissanceLinkyMaxToday_W = 0;

int intPuissanceLinkyMin05Today_W = 0; //UNIQUEMENT ENTRE 0 et 4 heures !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
String strPuissanceLinkyMin05Today_W;
int intReinitPuissanceLinkyMin05Today_W = 9999;

int intPuissanceLinkyMaxH2_W = 0;
String strPuissanceLinkyMaxH2_W;
String strMemoH2PuissanceLinkyMaxH2_W;

int intPuissanceLinkyMin05H2_W = 0;
String strPuissanceLinkyMin05H2_W;
String strMemoH2PuissanceLinkyMin05H2_W;

float floatPuissanceLinkyMaxJourAcheve_KW;
String strPuissanceLinkyMaxJourAcheve_KW;
String strPuissanceLinkyMaxJourAcheve_W;
String strHeurePuissanceLinkyMaxJourAcheve;

float floatPuissanceLinkyMin05JourAcheve_KW; //UNIQUEMENT ENTRE 0 et 4 heures !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
String strPuissanceLinkyMin05JourAcheve_KW;
String strPuissanceLinkyMin05JourAcheve_W;
String strHeurePuissanceLinkyMin05JourAcheve;

int intPuissanceLinkyMaxMois_W = 0;
String strPuissanceLinkyMaxMois_W;

int intPuissanceLinkyMin05Mois_W = 0;
String strPuissanceLinkyMin05Mois_W;

float floatPuissanceLinkyMaxMoisAcheve_KW;
String strPuissanceLinkyMaxMoisAcheve_KW;
String strPuissanceLinkyMaxMoisAcheve_W;

float floatPuissanceLinkyMin05MoisAcheve_KW;
String strPuissanceLinkyMin05MoisAcheve_KW;
String strPuissanceLinkyMin05MoisAcheve_W;

int intPuissanceLinkyMaxAn_W = 0;
String strPuissanceLinkyMaxAn_W;

int intPuissanceLinkyMin05An_W = 0;
String strPuissanceLinkyMin05An_W;

float floatPuissanceLinkyMaxAnAcheve_KW;
String strPuissanceLinkyMaxAnAcheve_KW;
String strPuissanceLinkyMaxAnAcheve_W;

float floatPuissanceLinkyMin05AnAcheve_KW;
String strPuissanceLinkyMin05AnAcheve_KW;
String strPuissanceLinkyMin05AnAcheve_W;

//*****

String strProdSolairePeriodekWh, strConsoLinkyPeriodekWh, strInjectionPeriodekWh;
String strAutoConsoPeriodekWh, strConsoHomePeriodekWh;
String strConsoLinkyHPJourAchevekWh;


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
//=============DETECTION NIVEAU 1=========================================================
// par pont de résistances simple et entrée analogique de l'ESP
#define NbCapteurs1 4                                              // =  nb de flotteurs  (index de 0 à 3)
#define NbNiveaux1 5                                               // =  nb de flotteurs + 1  (index de 0 à 4)
float TensionsReference1[NbCapteurs1] = { 0.75, 1.25, 1.8, 2.7 };  //  tension médiane générée entre 2 flotteurs
String strInfoNiveaux1[NbNiveaux1] = { "ALERTE < 20 l", "Attention < 45 l", "50 à 75 l", "75 à 100 l", "> 100 l" };
String strColorsNiveaux1[NbNiveaux1] = { "red", "red", "blue", "black", "black" };
float TensionCapteur1 = 0;
byte Niveau1;
byte Niveau1Prec;
String strNiveau1 = "#";
String strAffNiveau1 = "#";
String strColorNiveau1 = "blue";
String strDateTimeTodayMesureCapteur1;
// ATTENTION : GPIO36 (VP) utilisable uniquement en entrée.
//pas non plus de résistances pullup et pulldown internes intégrées
// = On ne peut pas utiliser pinMode(36, INPUT_PULLUP) ou pinMode(36, INPUT_PULLDOWN) )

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


//============= COURBES =========================================================
const int NBCourbesArecuperer = 6;                        //courbes = PicSolaire ProdSolaire Injection ConsoHome ConsoLinky  AutoConso
const int NBCourbesAfabriquer = NBCourbesArecuperer + 1;  //on fabrique en plus AutoProd = -AutoConso
String strCourbeX[NBCourbesAfabriquer + 1];               //0à7 :  0 non utilisé + 6 courbes 1 à 6 courbes 4,5,6 en négatif ; 7 idem 6 mais en positif (autoconso et autoprod)
const int NBCoordY = NBCourbesArecuperer + 3;             //  on rajoute PuissanceLinkyMax  Min05 et Tarif
String strCoordonneesFromSD[49][NBCoordY + 1];            //49 au maximun pour les demi heures sur 1 jour sinon 12 31 jours sinon 12 mois
String strCourbeAMJ;
String strCourbeTempoJour;
int intPeriodeGraph = 5;  //5 jour   3 mois   1 an


//======================================================================================
//=== ALARME -> les délais ci-dessous doivent majorer la durée programmée sur l'Alarme SOMFY
const int DelaiAlarmAppuiTelecommande = 1;  //en demi secondes => au moins 1/2 seconde entière actif
const int DelaiAlarmAvantAck = 5;           //en  secondes
const int ConstIntDelaiSortie = 35;

int CompteurIRQAlarm = 0;
int MemoCompteurIRQAlarm;
int LastMillisAlarm = 0;
int NumBoutonAlarm;  //1=ON  2=OFF
bool isAlarmeDeclenchee = false;
bool isSirenePermise = false;
int intStatutAlarm = 99;  //inconnu
int intStatutIntrusion = 0;
String strDateTimeDeclenchementAlarm = "";
bool AutorisationSirene = false;
int DelaiAlarmAppuiBoutonDemisecondes = 0;
int DelaiProcessAlarmSecondes = 0;
int PhaseProcessAlarm = 0;
int secondeOFF, secondeON;
int secondeDebutDeclenchementAlarme;
bool isDebutDeclenchementAlarme = true;
int DelaiDepuisDebutDeclenchementAlarme;
bool is3bips, is1bip, isACKOFFpostdeclenchement;

//======================================================================================
//============ SMS ET ESP113 ===========================================
bool boolAutorisationEnvoiSMS = false;
bool boolmotifLedRouge1 = false;  //eau
bool boolmotifLedRouge2 = false;  //220v
//
byte numOldSMSAlarme = 3;//pas d'alerte (pour ne pas envoyer 2 fois de suite un m^me SMS)
byte numOldSMSAlerteELEC = 5;//pas d'alerte
byte numOldSMSAlerteEAU = 7;//pas d'alerte
//

int DureeAlimentationESPB = 0;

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
    EtatLedStatutESP = !EtatLedStatutESP;
    digitalWrite(PinLedStatutESP, EtatLedStatutESP);
    //INITIALISATION SYSTEM=========================================================
    //ATTENTE PZEM &  //ATTENTE LINKY
    if (IsSimulParametresDemarrage) {
      IsOKPZEM = true;
      CptTic = 2;
      CptPulseLed = 2;
    }
    //-------------------------------
    //if ((IsOKPZEM) and (CptTic >= 2) and (CptPulseLed >= 2)) {
    if ((IsOKPZEM) and (CptTic >= 2)) {
      //LES PARAMETRES DE DEMARRAGE SONT OBTENUS
      //------------------------------------------------------------------------------
      //si nécessaire création des fichiers d'initialisation JOUR
      if (existFileByName(strNomFichierToday, 6)) {
        isOKStartDatasToday = RecupStartDatas(strNomFichierToday, 6);
      } else {
        isOKStartDatasToday = false;
      }
      if (!isOKStartDatasToday) {  //init données début jour
        strIndexPZEMkWh_DebutJourNew = strIndexPZEMkWh;
        strIndexPZEMkWh_DebutJour = strIndexPZEMkWh;
        strIndexTicEAST_DebutJourNew = strIndexTicEAST;
        strIndexTicEAST_DebutJour = strIndexTicEAST;
        strIndexTicEAIT_DebutJourNew = strIndexTicEAIT;
        strIndexTicEAIT_DebutJour = strIndexTicEAIT;
        MemoH6strIndexTicEASTJourAcheve = strIndexTicEAST;
        MemoH22strIndexTicEASTJourAcheve = strIndexTicEAST;
        if (structDateTimeToday.hour >= 6) { MemoH6strIndexTicEAST = strIndexTicEAST; }
        if (structDateTimeToday.hour >= 22) { MemoH22strIndexTicEAST = strIndexTicEAST; }
        IsCompletJourAcheve = false;
        StockageDebutJour();
      }
      strIndexPZEMkWh_DebutH2New = "";
      strIndexPZEMkWh_DebutH2 = "";
      strIndexPZEMkWh_FinH2 = "";                                       //on ne pourra pas faire le prochain calcul de ProdSolaire
      intPeriodeGraph = 5;                                              //5 jour   3 mois   1 an
      RecupDatasGraph(structDateTimeGraphJour, intPeriodeGraph, true);  //juste pour récupérer PowermaxToday
      intPZEMpuissanceSolaireMaxToday_W = intReinitPZEMpuissanceSolaireMaxToday_W;
      strPZEMpuissanceSolaireMaxToday_W = String(intPZEMpuissanceSolaireMaxToday_W);
      intPuissanceLinkyMaxToday_W = intReinitPuissanceLinkyMaxToday_W;
      strPuissanceLinkyMaxToday_W = String(intPuissanceLinkyMaxToday_W);
      intPuissanceLinkyMin05Today_W = intReinitPuissanceLinkyMin05Today_W;
      strPuissanceLinkyMin05Today_W = String(intPuissanceLinkyMin05Today_W);
      //Serial.print("Récupération intPZEMpuissanceSolaireMaxToday_W = ");Serial.println(intPZEMpuissanceSolaireMaxToday_W);
      //------------------------------------------------------------------------------
      //si nécessaire création des fichiers d'initialisation début MOIS
      if (existFileByName(strNomFichierToday, 4)) {  // voir CalcChemin
        isOKStartDatasMois = RecupStartDatas(strNomFichierToday, 4);
      } else {
        isOKStartDatasMois = false;
      }
      if (!isOKStartDatasMois) {  //init données mois
        strIndexPZEMkWh_DebutMoisNew = strIndexPZEMkWh;
        strIndexPZEMkWh_DebutMois = strIndexPZEMkWh;
        strIndexTicEAST_DebutMoisNew = strIndexTicEAST;
        strIndexTicEAST_DebutMois = strIndexTicEAST;
        strIndexTicEAIT_DebutMoisNew = strIndexTicEAIT;
        strIndexTicEAIT_DebutMois = strIndexTicEAIT;
        IsCompletMoisAcheve = false;
        StockageDebutMois();
      }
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
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
// PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM PZEM
void GESTION_PZEM() {
  float floatp;
  //IsOKPZEM = false;
  floatp = pzem.voltage();
  //Serial.print("PZEM floatp = ");Serial.println(floatp);
  strPZEMvoltage = String(floatp);
  if (strPZEMvoltage != "nan") {
    IsOKPZEM = true;
    CompteurAbsenceVoltagePZEM = 0;
    //--------------------------------------------------------
    floatp = pzem.power();
    int y = floatp;
    if (y > 3000) {
      y = 0;
    } else if (y < 0) {
      y = 0;
    }
    strPZEMpower_W = String(y);
    //if(strPZEMpower_W != "nan"){
    //} else {
    //    strPZEMpower_W = "-9";;
    //}

    //--------------------------------------------------------
    floatp = pzem.energy();
    String strPZEMWh = String(floatp);
    if (strPZEMWh != "nan") {
      floatPZEMIndexkWh = strPZEMWh.toFloat();
      strIndexPZEMkWh = String(floatPZEMIndexkWh);
    } else {
      floatPZEMIndexkWh = -9;
      strIndexPZEMkWh = "-9";
    }
    //--------------------------------------------------------
    /* 
        floatp = pzem.current();
        strPZEMcurrent = String(floatp); 
        if(strPZEMcurrent != "nan"){
        } else {
            strPZEMcurrent = "-9";
        }
        //--------------------------------------------------------
        floatp = pzem.frequency();
        strPZEMfrequency = String(floatp); 
        if(strPZEMfrequency != "nan"){
        } else {
            strPZEMfrequency = "-9";
        }
        //--------------------------------------------------------
        floatp = pzem.pf();
        strPZEMcosphi = String(floatp); 
        if(strPZEMcosphi != "nan"){
        } else {
            strPZEMcosphi = "-9";
        }  
        */
    //--------------------------------------------------------
  } else {
    //VOLTAGE ABSENT
    CompteurAbsenceVoltagePZEM++;
    if (CompteurAbsenceVoltagePZEM > 10) {
      IsOKPZEM = false;
      strPZEMvoltage = "-1";
      strPZEMpower_W = "-1";
      floatPZEMIndexkWh = -1;
      strIndexPZEMkWh = "-1";
      //strPZEMfrequency = "-1";
      //strPZEMcosphi = "-1";
      //strPZEMcurrent = "-1";
      if (CompteurAbsenceVoltagePZEM > 60000) { CompteurAbsenceVoltagePZEM = 10000; }
    }
  }  //end if voltage
  //--------------------------------------------------------
  // DEBUG  DEBUG  DEBUG  DEBUG  DEBUG  DEBUG  DEBUG  DEBUG
  //--------------------------------------------------------
  //pour calcul moyenne puissance solaire entre 2 pulses & calcul max
  intPZEMpower_W = strPZEMpower_W.toInt();
  SommePuissanceSolaire += intPZEMpower_W;
  nbSommePuissanceSolaire++;
  //
  if (intPZEMpower_W > intPZEMpuissanceSolaireMaxToday_W) {
    intPZEMpuissanceSolaireMaxToday_W = intPZEMpower_W;
    strPZEMpuissanceSolaireMaxToday_W = String(intPZEMpuissanceSolaireMaxToday_W);
    strHeurePZEMpuissanceSolaireMaxToday = String2(structDateTimeToday.hour) + "h" + String2(structDateTimeToday.min);
  }
  if (intPZEMpower_W > intPZEMpuissanceSolaireMaxH2_W) {
    intPZEMpuissanceSolaireMaxH2_W = intPZEMpower_W;
    strPZEMpuissanceSolaireMaxH2_W = String(intPZEMpuissanceSolaireMaxH2_W);
  }
  //--------------------------------------------------------
  //Serial.print("PZEM // ");
  //Serial.print("Tension:");Serial.print(strPZEMvoltage);Serial.print("V ");
  //Serial.print("PZEM Puissance:");    Serial.print(strPZEMpower_W);    Serial.print("W ");
  //Serial.print("Energie:");    Serial.print(strIndexPZEMkWh);    Serial.print("kWh ");
  //Serial.println("---------------------------------------");
  /*    
    //Serial.print("Courant:");    Serial.print(strPZEMcurrent);    Serial.println("A");
    //Serial.print("Fréquence:");    Serial.print(strPZEMfrequency);    Serial.println("Hz");
    //Serial.print("Cos phi:");    Serial.print(strPZEMcosphi);    Serial.println(" ");
    //Serial.println("---fin LecturePZEM");
    */
  if (IsOKPZEM) {
    DesactiverLEDRouge(2);
    EnvoiSMSAlerteELEC(5, 2);
    is1erPbPZEM = true;
  } else {
    ActiverLEDRouge(2);
    EnvoiSMSAlerteELEC(4, 2);
    CompteurPbPZEMdanslaDemiHeure++;
    CompteurPbPZEMdansleJour++;
    if (is1erPbPZEM) {
      is1erPbPZEM = false;
      PushClientWifiTextArea("ABSENCE 220v", false);
    }
  }
}  //END GESTION_PZEM


void ActiverLEDRouge(byte motif) {  //motif 1 = eau  2 = 220off
  switch (motif) {
    case 1:
      boolmotifLedRouge1 = true;
      break;
    case 2:
      boolmotifLedRouge2 = true;
      break;
  }
  boolEtatClignotantLedRouge = true;
  digitalWrite(PinX2_LedRouge, HIGH);
}
void DesactiverLEDRouge(byte motif) {  //motif 1 = eau  2 = 220off
  switch (motif) {
    case 1:
      boolmotifLedRouge1 = false;
      break;
    case 2:
      boolmotifLedRouge2 = false;
      break;
  }
  if (!(boolmotifLedRouge1 or boolmotifLedRouge2)) {
    boolEtatClignotantLedRouge = false;
    digitalWrite(PinX2_LedRouge, LOW);
  }
}

// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY
// LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY LINKY

void GESTION_IRQ_LED_LINKY() {
  if (isIRQLedLinkyTraitementEnCours) {
    //durée depuis le premier pulse
    unsigned long dureelinky = TimeMicrosEachLoop - TimeStartIRQLedLinky;
    if (dureelinky > 500000) {  // on attend que passent les rebonds max 6000W donc 1 pulse led toutes les 600ms
      CptPulseLed += 1;
      if (CptPulseLed >= 2) {  //pour éviter les erreurs d'affichage au démarrage de l'ESP et première mesure
        isokFirstPulseLed = true;
        //Serial.println("**************************LINKY LED");
        int NewCalcPuissanceActiveLed = (3600000000 - 1000000) / (TimeStartIRQLedLinky - LastTimeStartIRQLedLinky);  //normalement 3600W/Tsecondes
        if (NewCalcPuissanceActiveLed < 6000) {
          PuissanceActiveLed = NewCalcPuissanceActiveLed;
          //raz calcul de la moyenne solaire entre 2 pulses led
          MemoSommePuissanceSolaire = SommePuissanceSolaire;
          MemonbSommePuissanceSolaire = nbSommePuissanceSolaire;
          SommePuissanceSolaire = intPZEMpower_W;
          nbSommePuissanceSolaire = 1;
          //min----------
          if (is0h5h) { //on est forcément en consolinky !
            if (PuissanceActiveLed < intPuissanceLinkyMin05Today_W) {
              intPuissanceLinkyMin05Today_W = PuissanceActiveLed;
              strPuissanceLinkyMin05Today_W = String(intPuissanceLinkyMin05Today_W);
            }
            if (PuissanceActiveLed < intPuissanceLinkyMin05H2_W) {
              intPuissanceLinkyMin05H2_W = PuissanceActiveLed;
              strPuissanceLinkyMin05H2_W = String(intPuissanceLinkyMin05H2_W);
            }
          }
          //max-----------
          if (!IsInjection) {
            if (PuissanceActiveLed > intPuissanceLinkyMaxToday_W) {
              intPuissanceLinkyMaxToday_W = PuissanceActiveLed;
              strPuissanceLinkyMaxToday_W = String(intPuissanceLinkyMaxToday_W);
              strHeurePuissanceLinkyMaxToday = String2(structDateTimeToday.hour) + "h" + String2(structDateTimeToday.min);
            }
            if (PuissanceActiveLed > intPuissanceLinkyMaxH2_W) {
              intPuissanceLinkyMaxH2_W = PuissanceActiveLed;
              strPuissanceLinkyMaxH2_W = String(intPuissanceLinkyMaxH2_W);
            }
          }//-----------
        }
      }
      if (CptPulseLed > 1000) { CptPulseLed = 1; }
      LastTimeStartIRQLedLinky = TimeStartIRQLedLinky;
      isokForNewIRQLedLinky = true;  //prêt pour un nouveau traitement d'IRQ
      isIRQLedLinkyTraitementEnCours = false;
    }
  }  //end if (isIRQLedLinkyTraitementEnCours)
}  //END void GESTION_IRQ_LED_LINKY()



void GESTION_TICLINKY() {
  //TIC STANDARD  1 trame dure environ 1100 millisecondes (1,1 s)
  //if (Serial2.available() > 0) {  LE IF EST LA VERSION INITIALE
  String strx;
  while (Serial2.available() > 0) {
    char Data = Serial2.read();
    Data &= 0x7F;
    //Serial.print(Data);
    if (Data == 13) {  // Si le message se termine par un <CR> alors on traite le message
      //--------------------------------------------------------------------
      if (MsgTic.startsWith("SINSTS")) {          //puissance apparente soutirée
        strPappCONSO5 = MsgTic.substring(7, 12);  //5 chiffres ; determine si INJECTION = "00000" OU SOUTIRE
        IsInjection = (strPappCONSO5 == "00000");
        CptTic += 1;
        if (CptTic > 2) { IsStatusTicLinkyOk = true; }  // et reste true ensuite
        if (CptTic > 1000) { CptTic = 1; }
        //--------------------------------------------------------------------
      } else if (MsgTic.startsWith("SINSTI")) {  //puissance apparente injectée
        strPappINJ5 = MsgTic.substring(7, 12);   // 5 chiffres
        //--------------------------------------------------------------------
        //} else if (MsgTic.startsWith("LTARF")) {    //Libellé Tarif TEMPO en cours
        //    strPeriodeTempo = MsgTic.substring(9,18);
        //    if (strPeriodeTempo != strPeriodeTempoOld) {
        //        SelectPeriodeTempoFull();  //changement de période tempo
        //        strPeriodeTempoOld = strPeriodeTempo;
        //    }
        //--------------------------------------------------------------------
      } else if (MsgTic.startsWith("EASF")) {
        String strNumEASF = MsgTic.substring(4, 6);  //string "01" à "10"
        NumEASF = strNumEASF.toInt();                // entier 1 à 10
        //    if (NumEASF <= 6) { //PERIODES TEMPO 1 à 6
        //      strIndexTICLinky[NumEASF] = MsgTic.substring(7,16); // 9 chiffres;
        //    }
        //-----------INDEX ENERGIE ACTIVE SOUTIREE TOTALE (Wh)---------------------------------------------------------
      } else if (MsgTic.startsWith("EAST")) {
        strIndexTicEAST = MsgTic.substring(5, 14);  // 9 chiffres
                                                    //Serial.print("strIndexTicEAST=");Serial.println(strIndexTicEAST);
        //--------------------------------------------------------------------
      } else if (MsgTic.startsWith("EAIT")) {       //index puissance active injectée
        strIndexTicEAIT = MsgTic.substring(5, 14);  // 9 chiffres;
        //----------- POINT N COURBE DE CHARGE ACTIVE SOUTIREE--CCASN-------------------------------------------------------
      } else if (MsgTic.startsWith("CCASN")) {
        strx = MsgTic.charAt(5);
        if (strx != "-") {                              // évite CCASN-1
          strIndexTicCCASN = MsgTic.substring(21, 25);  // 4 chiffres
                                                        //Serial.print("CCASN=");Serial.println(MsgTic);
                                                        //Serial.print("CCASN=");Serial.println(strIndexTicCCASN);
        }
        //----------- POINT N COURBE DE CHARGE ACTIVE INJECTEE--CCAIN-------------------------------------------------------
      } else if (MsgTic.startsWith("CCAIN")) {
        strx = MsgTic.charAt(5);
        if (strx != "-") {                              // évite CCAIN-1
          strIndexTicCCAIN = MsgTic.substring(21, 25);  // 4 chiffres
                                                        //Serial.print("CCAIN=");Serial.println(strIndexTicCCAIN);
        }
        //--------------------------------------------------------------------
      }  //end de tous les else if
      //
      MsgTic = "";
    } else if (Data != 10) {   // On ignore le caractère LF (line feed)
      MsgTic += String(Data);  // Stockage des autres caractères de la phrase
    }                          //end if (Data == 13)
  }                            //END if/while (Serial2.available() > 0)
}  //END GESTION_TICLINKY()


void SelectPeriodeTempoFull() {
  //Serial.print("strPeriodeTempo=#");Serial.print(strPeriodeTempo);Serial.println("#");
  if (strPeriodeTempo.indexOf("HC") > -1) {
    //heures creuses
    if (strPeriodeTempo.indexOf("BLEU") > -1) {
      strPeriodeTempoRaccourci = "HC BLEU";
      strNumTarifActuel = "1";
      strColorTempo = "aqua";
    } else if (strPeriodeTempo.indexOf("BLANC") > -1) {
      strPeriodeTempoRaccourci = "HC BLANC";
      strNumTarifActuel = "3";
      strColorTempo = "SlateGray";
    } else if (strPeriodeTempo.indexOf("ROUGE") > -1) {
      strPeriodeTempoRaccourci = "HC ROUGE";
      strNumTarifActuel = "5";
      strColorTempo = "deeppink";
    } else {
      strPeriodeTempoRaccourci = "HC ???";
      strNumTarifActuel = "0";
      strColorTempo = "grey";
    }
  } else if (strPeriodeTempo.indexOf("HP") > -1) {
    //heures pleines
    if (strPeriodeTempo.indexOf("BLEU") > -1) {
      strPeriodeTempoRaccourci = "HP BLEU";
      strNumTarifActuel = "2";
      strColorTempo = "blue";
    } else if (strPeriodeTempo.indexOf("BLANC") > -1) {
      strPeriodeTempoRaccourci = "HP BLANC";
      strNumTarifActuel = "4";
      strColorTempo = "DarkSlateGray";
    } else if (strPeriodeTempo.indexOf("ROUGE") > -1) {
      strPeriodeTempoRaccourci = "HP ROUGE";
      strNumTarifActuel = "6";
      strColorTempo = "red";
    } else {
      strPeriodeTempoRaccourci = "HP ???";
      strNumTarifActuel = "0";
      strColorTempo = "grey";
    }
  } else {
    strPeriodeTempoRaccourci = " ";
    strNumTarifActuel = "6";
    strColorTempo = "red";
  }
  //strIndexTICLinky[0] = strNumTarifActuel;
}  //end SelectPeriodeTempoFull()



/////////////////////////////////////////////////////////////////////////////////////
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
// WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI WIFI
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
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE
// GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE GESTION DE l'HEURE

void CalcNextHour() {
  //Serial.println(">>> CalcNextHour <<<");
  structDateTimeToday.min = 0;
  structDateTimeToday.sec = 0;
  structDateTimeGMT.hour += 1;
  if (structDateTimeGMT.hour > 23) {
    structDateTimeGMT.hour = 0;
    structDateTimeGMT = NextDay(structDateTimeGMT);
  }
  CalcTimeTodayFromGMT();
}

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

void CalcTimeTodayFromGMT() {
  //uniquement si nouvelle année GMT on calcule les derniers dimanches pour déterminer heure été/hiver
  if (structDateTimeGMT.year > intGMT_yearOld) {
    int an4 = structDateTimeGMT.year / 4;
    int an100 = structDateTimeGMT.year / 100;
    int an400 = structDateTimeGMT.year / 400;
    int an0 = structDateTimeGMT.year + an4 - an100 + an400;
    DayDernierDimancheMars = 31 - (5 + an0) % 7;
    DayDernierDimancheOctobre = 31 - (2 + an0) % 7;
    intGMT_yearOld = structDateTimeGMT.year;
    //Serial.print("DayDernierDimancheOctobre = ");Serial.println(DayDernierDimancheOctobre);
  }
  //----------------------------------------------------
  CalculDeltaGMTHeureEteHiver();
  //---------------------------------------------------
  structDateTimeToday.year = structDateTimeGMT.year;
  structDateTimeToday.month = structDateTimeGMT.month;
  structDateTimeToday.mday = structDateTimeGMT.mday;
  structDateTimeToday.wday = structDateTimeGMT.wday;
  structDateTimeToday.hour = structDateTimeGMT.hour + DeltaGMTHeureEteHiver;
  if (structDateTimeToday.hour > 23) {
    structDateTimeToday.hour = structDateTimeToday.hour - 24;
    structDateTimeToday = NextDay(structDateTimeToday);
    structDateTimeGraphJour = structDateTimeToday;
    DeltaJoursGraph = 0;
    structDateTimeGraphMois = structDateTimeToday;
    DeltaMoisGraph = 0;
    structDateTimeGraphAn = structDateTimeToday;
    DeltaAnGraph = 0;
  }
}  // end CalcTimeTodayFromGMT


void MAJstrDateTimeToday() {
  //Serial.println("----------MAJstrDateTimeToday--------");
  strDateTimeToday = String2(structDateTimeToday.mday) + "/" + String2(structDateTimeToday.month) + "/" + String(structDateTimeToday.year) + " " + String2(structDateTimeToday.hour) + ":" + String2(structDateTimeToday.min);  //+ ":" + String2(structDateTimeToday.sec)
  strNomFichierToday = StructDateTime_2_NomFichier(structDateTimeToday, 5);
  //
  structDateTimeJourAcheve = PreviousDay(structDateTimeToday);
  strNomFichierJourAcheve = StructDateTime_2_NomFichier(structDateTimeJourAcheve, 5);
  strDateJourAcheve = String2(structDateTimeJourAcheve.mday) + "/" + String2(structDateTimeJourAcheve.month) + "/" + String(structDateTimeJourAcheve.year);

  //
  CalcNewIndexH2();
  //
  //Serial.print("OLDCompteurSecondesJour = ");Serial.println(CompteurSecondesJour);
  CompteurSecondesJour = (structDateTimeToday.hour * 3600) + (structDateTimeToday.min * 60) + structDateTimeToday.sec;
  //Serial.print("NEWCompteurSecondesJour = ");Serial.println(CompteurSecondesJour);
  //DEBUG
  //Serial.print("strDateTimeToday:");Serial.println(strDateTimeToday);
  //Serial.print("strNomFichierToday:");Serial.println(strNomFichierToday);
  //Serial.print("strNomFichierJourAcheve:");Serial.println(strNomFichierJourAcheve);
  //Serial.println("-----------------------------");
}

String StructDateTime_2_NomFichier(structDateTime structDateTimeX, int typeperiode) {  //1an 3mois 5jour
  switch (typeperiode) {
    case 1:
      return String(structDateTimeX.year);
      break;
    case 3:
      return String(structDateTimeX.year) + "-" + String2(structDateTimeX.month);
      break;
    case 5:
      return String(structDateTimeX.year) + "-" + String2(structDateTimeX.month) + "-" + String2(structDateTimeX.mday);
      break;
  }
}

// HEURE ETE / HIVER GMT+1 ou +2
void CalculDeltaGMTHeureEteHiver() {  //à faire au démarrage et à chaque changement d'heure = lors de la synchro Internet
  //Heure été -> hiver : dernier dimanche d'octobre à 1h UTC (à 3h locale GMT+2  il est 2h locale GMT+1)
  //Heure hiver -> été : dernier dimanche de mars à 1h UTC (à 2h locale GMT+1  il est 3h locale GMT+2)
  switch (structDateTimeGMT.month) {
    case 10:
      if (structDateTimeGMT.mday == DayDernierDimancheOctobre) {
        if (structDateTimeGMT.hour >= 1) {
          DeltaGMTHeureEteHiver = 1;  //hiver
        } else {
          DeltaGMTHeureEteHiver = 2;  //été
        }
      } else if (structDateTimeGMT.mday > DayDernierDimancheOctobre) {
        DeltaGMTHeureEteHiver = 1;  //hiver
      } else {
        DeltaGMTHeureEteHiver = 2;  //été
      }
      break;
    case 3:
      if (structDateTimeGMT.mday == DayDernierDimancheMars) {
        if (structDateTimeGMT.hour >= 1) {
          DeltaGMTHeureEteHiver = 2;  //été
        } else {
          DeltaGMTHeureEteHiver = 1;  //hiver
        }
      } else if (structDateTimeGMT.mday > DayDernierDimancheMars) {
        DeltaGMTHeureEteHiver = 2;  //été
      } else {
        DeltaGMTHeureEteHiver = 1;  //hiver
      }
      break;
    default:
      if ((structDateTimeGMT.month > 10) || (structDateTimeGMT.month < 3)) {
        DeltaGMTHeureEteHiver = 1;  //hiver
      } else {
        DeltaGMTHeureEteHiver = 2;  //été
      }
      break;
  }
  //Serial.print("DeltaGMTHeureEteHiver = ");Serial.println(DeltaGMTHeureEteHiver);
}  //END CalculDeltaGMTHeureEteHiver


int NbJoursDuMois(int mois, int year) {
  int DernierJourDuMois[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  if (((year % 4) == 0) && (mois == 2)) {
    return DernierJourDuMois[mois - 1] + 1;
  } else {
    return DernierJourDuMois[mois - 1];
  }
}


structDateTime NextDay(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.wday += 1;
  if (DTProv.wday > 6) { DTProv.wday = 0; }
  DTProv.mday += 1;
  if (DTProv.mday > NbJoursDuMois(DTProv.month, DTProv.year)) {
    DTProv.mday = 1;
    DTProv.month += 1;
    if (DTProv.month > 12) {
      DTProv.month = 1;
      DTProv.year += 1;
    }
  }
  return DTProv;
}  //end NextDay


structDateTime PreviousDay(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.wday -= 1;
  if (DTProv.wday < 0) { DTProv.wday = 6; }
  DTProv.mday -= 1;
  if (DTProv.mday < 1) {
    //changement de mois
    DTProv.month -= 1;
    if (DTProv.month < 1) {
      DTProv.month = 12;
      DTProv.year -= 1;
    }
    DTProv.mday = NbJoursDuMois(DTProv.month, DTProv.year);
  }
  return DTProv;
}  //end PreviousDay


structDateTime NextMonth(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.month += 1;
  if (DTProv.month > 12) {
    DTProv.month = 1;
    DTProv.year += 1;
  }
  return DTProv;
}  //end NextMonth


structDateTime PreviousMonth(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.month -= 1;
  if (DTProv.month < 1) {
    DTProv.month = 12;
    DTProv.year -= 1;
  }
  return DTProv;
}  //end PreviousMonth


structDateTime NextYear(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.year += 1;
  return DTProv;
}  //end NextYear


structDateTime PreviousYear(structDateTime DTX) {
  structDateTime DTProv = DTX;
  DTProv.year -= 1;
  return DTProv;
}  //end PreviousYear



void Calc_structDateTimeUnDuMoisPrec() {
  structDateTimeUnDuMoisPrec.mday = 1;
  structDateTimeUnDuMoisPrec.year = structDateTimeToday.year;
  structDateTimeUnDuMoisPrec.month = structDateTimeToday.month - 1;
  if (structDateTimeUnDuMoisPrec.month < 1) {
    structDateTimeUnDuMoisPrec.month = 12;
    structDateTimeUnDuMoisPrec.year--;
  }
}


void CalcNewIndexH2() {
  IndexH2Precedent = IndexH2;
  IndexH2 = structDateTimeToday.hour * 2;
  if (structDateTimeToday.min >= 30) { IndexH2++; }  //de 0 à 47 n° de la demi-heure
}

//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
//  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL  EMAIL
void send_email(int typeemail) {  // typeemail : 1=fichier MOIS    2= fichier MOIS précédent
  String strCheminFichierMail, strNomFichierMail;
  ESP_Mail_Session session;
  SMTP_Message message;
  session.server.host_name = SMTP_HOST;
  session.server.port = SMTP_PORT;
  session.login.email = AUTHOR_EMAIL;
  session.login.password = AUTHOR_PASSWORD;
  message.sender.name = EMAIL_TITLE;
  message.sender.email = AUTHOR_EMAIL;
  message.subject = EMAIL_SUBJECT;
  message.addRecipient(RECIPIENT_NAME, RECIPIENT_EMAIL);
  // construction du corps du message (inclusion d'un nombre aléatoire)   // AVEC CHAR
  //char message_content[100]; // ici ajusté à 100 caractères maximum
  //sprintf(message_content, "Random value = %.2f", random(10000)/100.0);//avec format affichage "Random value = %.2f °C"
  infoSDcapacity();
  message.text.content = strDateTimeToday + "  SDcard=" + strSDcapacity;
  message.priority = esp_mail_smtp_priority::esp_mail_smtp_priority_normal;
  //pièces jointes
  switch (typeemail) {
    case 1:  // fichier MOIS Today
      strNomFichierMail = String(structDateTimeToday.year) + "-" + String2(structDateTimeToday.month);
      strCheminFichierMail = CalcChemin(strNomFichierMail, 3);
      break;
    case 2:  // fichier Mois PREC
      Calc_structDateTimeUnDuMoisPrec();
      strNomFichierMail = String(structDateTimeUnDuMoisPrec.year) + "-" + String2(structDateTimeUnDuMoisPrec.month);
      strCheminFichierMail = CalcChemin(strNomFichierMail, 3);
      break;
    case 3:  //fichier Jour
      strNomFichierMail = strNomFichierToday;
      strCheminFichierMail = CalcChemin(strNomFichierMail, 5);
      break;
    case 4:  //fichier Jour PREC
      strNomFichierMail = strNomFichierJourAcheve;
      strCheminFichierMail = CalcChemin(strNomFichierMail, 5);
      break;
  }
  /*exemple avec 2 pièces jointes
    SMTP_Attachment att[2]; //ou + si d'autres fichiers joints
    int attIndex = 0;
    //att[attIndex].descr.filename = charNomFichierDATAH2; //QUI APPARAIT DANS LE MAIL COMME NOM DE LA PIECE JOINTE  
    //att[attIndex].file.path = charNomFichierDATAH2;
    att[attIndex].descr.mime = "text/plain";
    att[attIndex].descr.description = "This is ... ";
    att[attIndex].file.storage_type = esp_mail_file_storage_type_sd;
    att[attIndex].descr.transfer_encoding = Content_Transfer_Encoding::enc_base64;
    message.addAttachment(att[attIndex]);
    //----------------------------
    // 2eme fichier à joindre
    attIndex++;
    //att[attIndex].descr.filename = charNomFichierDATAHISTOJOURS; //QUI APPARAIT DANS LE MAIL COMME NOM DE LA PIECE JOINTE  
    //att[attIndex].file.path = charNomFichierDATAHISTOJOURS;
    att[attIndex].descr.mime = "text/plain";
    att[attIndex].descr.description = "This is ... ";
    att[attIndex].file.storage_type = esp_mail_file_storage_type_sd;
    att[attIndex].descr.transfer_encoding = Content_Transfer_Encoding::enc_base64;
    message.addAttachment(att[attIndex]);
    */
  //----------------------------
  //Serial.print("strCheminFichierMail : ");Serial.println(strCheminFichierMail);
  SMTP_Attachment att[1];
  int attIndex = 0;
  att[attIndex].descr.filename = strCheminFichierMail;  //QUI APPARAIT DANS LE MAIL COMME NOM DE LA PIECE JOINTE
  att[attIndex].file.path = strCheminFichierMail;
  att[attIndex].descr.mime = "text/plain";
  att[attIndex].descr.description = "This is ... ";
  att[attIndex].file.storage_type = esp_mail_file_storage_type_sd;
  att[attIndex].descr.transfer_encoding = Content_Transfer_Encoding::enc_base64;
  message.addAttachment(att[attIndex]);
  //---------------------------------
  //Serial.println("SMTP CONNEXION
  if (!smtp.connect(&session)) {  // connexion au serveur SMTP
    strSendEmailReport = strDateTimeToday + "  Erreur connexion au serveur SMTP  " + strCheminFichierMail;
  } else if (!MailClient.sendMail(&smtp, &message)) {  // envoi du email
    strSendEmailReport = ">>> ERREUR ENVOI EMAIL : " + strCheminFichierMail + smtp.errorReason();
  } else {
    strSendEmailReport = ">>> ENVOI EMAIL OK : " + strCheminFichierMail;
  }
  PushClientWifiTextArea(strSendEmailReport, true);
}  //END send_email()


// Affichage d'infos dans le moniteur série pendant l'envoi du email
void smtpCallback(SMTP_Status status) {
  Serial.println(status.info());
}


//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
//SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD SDCARD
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


String CalcChemin(String strnomfichier, int typechemin) {
  String strCheminFichier, strRep;
  switch (typechemin) {
    case 0:  //        /nom.txt
      strRep = "/";
      strCheminFichier = strRep + strnomfichier + ".txt";
      break;
    case 1:  //        /Anom.txt
      strRep = "/";
      strCheminFichier = strRep + "A" + strnomfichier.substring(0, 4) + ".txt";
      break;
    case 2:  //        /DAnom.txt
      strRep = "/";
      strCheminFichier = strRep + "DA" + strnomfichier.substring(0, 4) + ".txt";
      break;
    case 3:  //        /AAAA/Mmois.txt
      strRep = "/" + strnomfichier.substring(0, 4) + "/";
      strCheminFichier = strRep + "M" + strnomfichier.substring(5, 7) + ".txt";
      break;
    case 4:  //        /AAAA/DMmois.txt
      strRep = "/" + strnomfichier.substring(0, 4) + "/";
      strCheminFichier = strRep + "DM" + strnomfichier.substring(5, 7) + ".txt";
      break;
    case 5:  //        /AAAA-MM/Jjour.txt
      strRep = "/" + strnomfichier.substring(0, 7) + "/";
      strCheminFichier = strRep + "J" + strnomfichier.substring(8, 10) + ".txt";
      break;
    case 6:  //        /AAAA-MM/DJjour.txt
      strRep = "/" + strnomfichier.substring(0, 7) + "/";
      strCheminFichier = strRep + "DJ" + strnomfichier.substring(8, 10) + ".txt";
      break;
  }  // end switch
  strGlobalCalcChemin_Repertoire = strRep;
  //Serial.print("strCheminFichier=");Serial.println(strCheminFichier);
  //Serial.print("strGlobalCalcChemin_Repertoire=");Serial.println(strGlobalCalcChemin_Repertoire);
  return strCheminFichier;
}


bool existFileByName(String strnomfichier, int typechemin) {
  String strRep;
  String strCheminFichier = CalcChemin(strnomfichier, typechemin);
  int ArrayLength = strCheminFichier.length() + 1;  //The +1 is for the 0x00h Terminator
  char CharFromStr[ArrayLength];
  strCheminFichier.toCharArray(CharFromStr, ArrayLength);
  return existFile(SD, CharFromStr);
}


bool existFile(fs::FS &fs, const char *path) {
  //Serial.printf("test exist file: %s\n", path);
  File file = fs.open(path);
  //Serial.println("fin tentative d'ouverture fichier");
  if (!file) {
    //Serial.print(path);Serial.println(" N'EXISTE PAS");
    return false;
  }
  //Serial.print(path);Serial.println(" EXISTE");
  file.close();
  return true;
}

void writeFile(fs::FS &fs, const char *path, const char *message) {
  //Serial.printf("Writing file: %s\n", path);
  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    //Serial.println("Failed to open file for writing ");
    return;
  }
  if (file.print(message)) {
    //Serial.println("Ecriture fichier OK ");
  } else {
    //Serial.println("Erreur écriture Fichier ");
  }
  file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message) {
  //Serial.printf("Appending to file: %s\n", path);
  File file = fs.open(path, FILE_APPEND);
  if (!file) {
    //Serial.println("Failed to open file for appending");
    return;
  }
  if (file.print(message)) {
    //Serial.println("Ajout au fichier OK");
  } else {
    //Serial.println("Erreur ajout au fichier");
  }
  file.close();
}

void deleteFile(fs::FS &fs, const char *path) {
  //Serial.printf("Deleting file: %s\n", path);
  if (fs.remove(path)) {
    //Serial.println("File deleted");
  } else {
    //Serial.println("Delete failed");
  }
}

void listDirToSerial(fs::FS &fs, const char *dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\n", dirname);
  File root = fs.open(dirname);
  if (!root) {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("Not a directory");
    return;
  }
  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDirToSerial(fs, file.name(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

void readFileToSerial(fs::FS &fs, const char *path) {
  Serial.printf("Reading file: %s\n", path);
  File file = fs.open(path);
  if (!file) {
    Serial.println("Failed to open file for reading");
    return;
  }
  Serial.print("Read from file: ");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}

void createDir(fs::FS &fs, const char *path) {
  //Serial.printf("Creating Dir: %s\n", path);
  if (fs.mkdir(path)) {
    //Serial.println("Dir created");
  } else {
    //Serial.println("mkdir failed");
  }
}

//------------------------------------------
//FONCTIONS SDCARD INUTILES POUR CE PROJET
/*
void TestSDcard(){
    Serial.println("START TEST SD CARD");
    if(!SD.begin()){
        Serial.println("Card Mount Failed");
        return;
    }
    uint8_t cardType = SD.cardType();
    if(cardType == CARD_NONE){
        Serial.println("No SD card attached");
        return;
    }
    Serial.print("SD Card Type: ");
    if(cardType == CARD_MMC){
        Serial.println("MMC");
    } else if(cardType == CARD_SD){
        Serial.println("SDSC");
    } else if(cardType == CARD_SDHC){
        Serial.println("SDHC");
    } else {
        Serial.println("UNKNOWN");
    }
    uint64_t cardSize = SD.cardSize() / (1024 * 1024);
    Serial.printf("SD Card Size: %lluMB\n", cardSize);
    listDirToSerial(SD, "/", 0);
    createDir(SD, "/mydir");
    listDirToSerial(SD, "/", 0);
    removeDir(SD, "/mydir");
    listDirToSerial(SD, "/", 2);
    Serial.println("TEST hello.txt write & append");
    writeFile(SD, "/hello.txt", "AAA;BBB;111;222\n");
    appendFile(SD, "/hello.txt", "CCC;DDD;333;444\n");
    Serial.println("TEST hello.txt read & foo.txt delete");
    readFileToSerial(SD, "/hello.txt");
    deleteFile(SD, "/foo.txt");
    Serial.println("TEST rename hello.txt -> foo.txt");
    renameFile(SD, "/hello.txt", "/foo.txt");
    readFileToSerial(SD, "/foo.txt");
    testFileIO(SD, "/test.txt");
    Serial.print("Used space / Total space = ");
    Serial.println(strSDcapacity);
    Serial.printf("---------FIN DU TEST SDCARD -------------------------------");    
}//END TESTSDCARD
//--------------------

//--------------------

//--------------------
void removeDir(fs::FS &fs, const char * path){
    Serial.printf("Removing Dir: %s\n", path);
    if(fs.rmdir(path)){
        Serial.println("Dir removed");
    } else {
        Serial.println("rmdir failed");
    }
}
//--------------------

//--------------------
void renameFile(fs::FS &fs, const char * path1, const char * path2){
    Serial.printf("Renaming file %s to %s\n", path1, path2);
    if (fs.rename(path1, path2)) {
        Serial.println("File renamed");
    } else {
        Serial.println("Rename failed");
    }
}


//--------------------
void testFileIO(fs::FS &fs, const char * path){
    File file = fs.open(path);
    static uint8_t buf[512];
    size_t len = 0;
    uint32_t start = millis();
    uint32_t end = start;
    if(file){
        len = file.size();
        size_t flen = len;
        start = millis();
        while(len){
            size_t toRead = len;
            if(toRead > 512){
                toRead = 512;
            }
            file.read(buf, toRead);
            len -= toRead;
        }
        end = millis() - start;
        Serial.printf("%u bytes read for %u ms\n", flen, end);
        file.close();
    } else {
        Serial.println("Failed to open file for reading");
    }
    file = fs.open(path, FILE_WRITE);
    if(!file){
        Serial.println("Failed to open file for writing");
        return;
    }
    size_t i;
    start = millis();
    for(i=0; i<2048; i++){
        file.write(buf, 512);
    }
    end = millis() - start;
    Serial.printf("%u bytes written for %u ms\n", 2048 * 512, end);
    file.close();
}
*/


int LectureFichier(String strcheminfichier) {
  //Serial.println("///////////////////////////LECTURE FICHIER/////////////////////////////////////////////////");
  //Serial.print("LectureFichier ");Serial.println(strcheminfichier);
  //----- chemin fichier ----------------------------
  int ArrayLength = strcheminfichier.length() + 1;  //The +1 is for the 0x00h Terminator
  char chararrayCheminFichier[ArrayLength];
  strcheminfichier.toCharArray(chararrayCheminFichier, ArrayLength);
  //-------------------------------------------------
  int nlignefichier = 0;
  strlignefichierlu[0] = "";
  File file = SD.open(chararrayCheminFichier);
  if (!file) {
    //le fichier du jour/mois/an n'existe pas
    //Serial.println("Fichier NON TROUVE");
    //Serial.println("///////////////////////////FIN LECTURE FICHIER/////////////////////////////////////////////////");
    return 0;
  } else {
    //Serial.println("LECTURE FICHIER ----------------------------------------------------");
    //Serial.println("Fichier TROUVE");
    while (file.available()) {
      char ch = file.read();
      //Serial.print("ch=");Serial.println(ch);
      if (ch == '\n') {  //ligne suivante
        nlignefichier++;
        //Serial.println("|n");
        //Serial.print("nlignefichier=");Serial.println(nlignefichier);
        strlignefichierlu[nlignefichier] = "";
      } else if ((ch == '\r')) {  //on vient de récupérer une ligne ou X ou Yn
                                  //on ignore
                                  //Serial.print("|r");
      } else {
        strlignefichierlu[nlignefichier] += ch;
        //Serial.print("strlignefichierlu[");Serial.print(nlignefichier);Serial.print("]=");Serial.println(strlignefichierlu[nlignefichier]);
      }
    }  //end while(file.available()
    //============================================================
    file.close();
    //Serial.print("nlignefichier = ");Serial.println(nlignefichier);
    //Serial.println("///////////////////////////FIN LECTURE FICHIER/////////////////////////////////////////////////");
    return nlignefichier;
  }
}  //END LectureFichier


bool RecupStartDatas(String strNomFichier, int typechemin) {
  //Serial.println("*********************************RecupStartDatas************************************");
  bool boolreturn = false;
  unsigned long TimeRecupDatasFichier1 = micros();
  String strCheminFichier = CalcChemin(strNomFichier, typechemin);
  int i = 0;
  int nlignefichiermax = LectureFichier(strCheminFichier);
  //Serial.print("nlignefichiermax = ");Serial.println(nlignefichiermax);
  if (nlignefichiermax == 0) {
    boolreturn = false;
  } else {
    //Serial.print("strlignefichierlu[i] = ");Serial.println(strlignefichierlu[i]);
    if (strlignefichierlu[i] == "@1") {  //la ligne 0 contient @1 ?
      i++;
      //-------------------------------------------------------------------
      switch (typechemin) {
        case 2:  //datas debut an
          i++;   //on saute la ligne strDateTimeToday
          strIndexPZEMkWh_DebutAnNew = strlignefichierlu[i];
          i++;
          strIndexTicEAST_DebutAnNew = strlignefichierlu[i];
          i++;
          strIndexTicEAIT_DebutAnNew = strlignefichierlu[i];
          i++;
          strIndexPZEMkWh_DebutAn = strIndexPZEMkWh_DebutAnNew;
          strIndexTicEAST_DebutAn = strIndexTicEAST_DebutAnNew;
          strIndexTicEAIT_DebutAn = strIndexTicEAIT_DebutAnNew;
          break;
        case 4:  //datas debut mois
          i++;   //on saute la ligne strDateTimeToday
          strIndexPZEMkWh_DebutMoisNew = strlignefichierlu[i];
          i++;
          strIndexTicEAST_DebutMoisNew = strlignefichierlu[i];
          i++;
          strIndexTicEAIT_DebutMoisNew = strlignefichierlu[i];
          i++;
          strIndexPZEMkWh_DebutMois = strIndexPZEMkWh_DebutMoisNew;
          strIndexTicEAST_DebutMois = strIndexTicEAST_DebutMoisNew;
          strIndexTicEAIT_DebutMois = strIndexTicEAIT_DebutMoisNew;
          break;
        case 6:  //datas debut jour
          i++;   //on saute la ligne strDateTimeToday
          strIndexPZEMkWh_DebutJourNew = strlignefichierlu[i];
          i++;
          strIndexTicEAST_DebutJourNew = strlignefichierlu[i];
          i++;
          strIndexTicEAIT_DebutJourNew = strlignefichierlu[i];
          i++;
          strIndexPZEMkWh_DebutJour = strIndexPZEMkWh_DebutJourNew;
          strIndexTicEAST_DebutJour = strIndexTicEAST_DebutJourNew;
          strIndexTicEAIT_DebutJour = strIndexTicEAIT_DebutJourNew;
          if (strlignefichierlu[i] == "@6") {
            i++;
            MemoH6strIndexTicEAST = strlignefichierlu[i];
            i++;
          }
          if (strlignefichierlu[i] == "@7") {
            i++;
            MemoH22strIndexTicEAST = strlignefichierlu[i];
          }
          break;
      }  //end switch
      //-------------------------------------------------------------------
      boolreturn = true;
      //Serial.print("boolreturn = ");Serial.println(boolreturn);
    } else {
      boolreturn = false;
    }
  }
  unsigned long TimeRecupDatasFichier2 = micros();
  //Serial.print("RecupStartDatas->");Serial.print(TimeRecupDatasFichier2 - TimeRecupDatasFichier1 );Serial.println(" micro secondes");
  //Serial.println("*********************************End RecupStartDatas************************************");
  return boolreturn;
}  //END RecupStartDatas


void EnvoiInfosDebutPeriodes() {
  String strX = "";
  strX += "-------------------------------- \r\n";
  strX += "Valeurs Debut Periode :\r\n";
  strX += "JOUR\r\n";
  strX += "strIndexPZEMkWh = " + strIndexPZEMkWh_DebutJourNew + LFCR;
  strX += "strIndexTicEAST = " + strIndexTicEAST_DebutJourNew + LFCR;
  strX += "strIndexTicEAIT = " + strIndexTicEAIT_DebutJourNew + LFCR;
  strX += "MOIS\r\n";
  strX += "strIndexPZEMkWh = " + strIndexPZEMkWh_DebutMoisNew + LFCR;
  strX += "strIndexTicEAST = " + strIndexTicEAST_DebutMoisNew + LFCR;
  strX += "strIndexTicEAIT = " + strIndexTicEAIT_DebutMoisNew + LFCR;
  strX += "AN\r\n";
  strX += "strIndexPZEMkWh = " + strIndexPZEMkWh_DebutAnNew + LFCR;
  strX += "strIndexTicEAST = " + strIndexTicEAST_DebutAnNew + LFCR;
  strX += "strIndexTicEAIT = " + strIndexTicEAIT_DebutAnNew + LFCR;
  PushClientWifiTextArea(strX, true);
}  //end EnvoiInfosDebutPeriodes()

void RecupDatasGraph(structDateTime structDateTimeGraphX, int typechemin, bool isOnlyRecupPowerMaxTodayAtStartup) {
  //si isOnlyRecupPowerMaxTodayAtStartup = true, on ne fabrique pas les courbes uniquement lecture du pic et on garde le max
  //Serial.println("**********RecupDatasGraph************************************");
  unsigned long TimeRecupDatasFichier1 = micros();
  String strcoordxy0;
  String strNomFichier, strCheminFichier;
  //----- chemin fichier ----------------------------
  strNomFichier = StructDateTime_2_NomFichier(structDateTimeGraphX, typechemin);
  strCheminFichier = CalcChemin(strNomFichier, typechemin);
  int ArrayLength = strCheminFichier.length() + 1;  //The +1 is for the 0x00h Terminator
  char chararrayCheminFichier[ArrayLength];
  strCheminFichier.toCharArray(chararrayCheminFichier, ArrayLength);
  //Serial.print("chararrayCheminFichier=");Serial.println(chararrayCheminFichier);
  //-------------------------------------------------
  const int nbElementsDatasFinAlireIndex4 = 11;             //après le @4  
  String strDatasFinIndex4[nbElementsDatasFinAlireIndex4];  //après le @4
  //-------------------------------------------------

  File file = SD.open(chararrayCheminFichier);
  if (!file) {
    Serial.print("ERREUR OUVERTURE FICHIER : ");
    Serial.println(chararrayCheminFichier);
    if (isOnlyRecupPowerMaxTodayAtStartup) {
      intReinitPZEMpuissanceSolaireMaxToday_W = 0;
      intReinitPuissanceLinkyMaxToday_W = 0;
      intReinitPuissanceLinkyMin05Today_W = 9999;
    } else {
      strCourbeX[0] = "";
      for (int j = 0; j < 48; j++) { strCourbeX[0] += "null,"; }
      strCourbeX[0] += "null";  // le 49ème sans virgule après
      strCourbeAMJ = strNomFichier + "$";
      for (int i = 1; i <= NBCourbesAfabriquer; i++) {
        strCourbeAMJ += strCourbeX[0] + "$";
      }
      strCourbeAMJ += "£";
      for (int i = 0; i < nbElementsDatasFinAlireIndex4; i++) { strCourbeAMJ += " $"; }
      //Serial.print("strCourbeAMJ=");
      //Serial.println(strCourbeAMJ);
    }
  } else {  //file OK
    int posXouY = 0;
    int numbaliseactive = 0;
    String strvalue = "";
    int indexb4 = 0;
    int abscissefichier;
    int abscissecourbe = 0;
    for (int i = 0; i < nbElementsDatasFinAlireIndex4; i++) { strDatasFinIndex4[i] = ""; }
    // RECUPERATION DES DONNEES DU FICHIER JOUR/MOIS/AN
    bool ContinuerLecture = true;
    while ((file.available()) and (ContinuerLecture)) {
      char ch = file.read();
      //Serial.print(">");Serial.print(ch);
      if (ch == '\n') {
        //ligne suivante
        strvalue = "";
        posXouY = 0;
      } else if ((ch == ';') or (ch == '\r')) {  //on vient de récupérer une ligne ou X ou Yn
        switch (numbaliseactive) {
          case 0:  //init
            if (strvalue == "@2") {
              numbaliseactive = 2;
            }
            if (strvalue == "@4") {
              numbaliseactive = 4;
              //Serial.println("********** SECTION @4 **************");
            }
            break;
          case 2:  
            if (strvalue == "@4") {
              numbaliseactive = 4;
            } else {    //*******************************section @2
              if (posXouY == 0) {
                //position 0 donne une abscisse (période mesurée)
                //Serial.print("strvalue.toInt() = ");Serial.println(strvalue.toInt());
                abscissefichier = strvalue.toInt();
                //Serial.print("abscissefichier = ");Serial.println(abscissefichier);
                //Serial.print("abscissecourbe = ");Serial.println(abscissecourbe);
                //est-ce l'abscisse attendue pour la courbe ?
                if (abscissefichier != abscissecourbe) {
                  //on comble les données null pour les abscisses inexistantes
                  for (int abs = abscissecourbe; abs < abscissefichier; abs++) {
                    //Serial.print("*");
                    strCoordonneesFromSD[abs][0] = String(abs);
                    for (int j = 1; j <= NBCoordY; j++) { strCoordonneesFromSD[abs][j] = "null"; }
                    abscissecourbe++;  //abscisse suivante attendue
                  }
                  strCoordonneesFromSD[abscissefichier][0] = String(abscissefichier);
                  //Serial.println("");
                  //Serial.print("abscissefichier = ");Serial.println(abscissefichier);
                  //Serial.print("abscissecourbe = ");Serial.println(abscissecourbe);
                }
              } else {  //on est sur les datas et la bonne abscisse courbe attendue
                //Serial.print("posXouY = ");Serial.println(posXouY);
                if (posXouY <= NBCoordY) {
                  //Serial.print("else abscissecourbe = ");Serial.println(abscissecourbe);
                  //Serial.print("strvalue = ");Serial.println(strvalue);
                  strCoordonneesFromSD[abscissecourbe][posXouY] = strvalue;
                  if (isOnlyRecupPowerMaxTodayAtStartup) {
                    //Serial.print("posXouY = ");Serial.println(posXouY);
                    int intp;
                    if (posXouY == 1) {  //puissancemaxsolaire
                      int intp = 1000 * strvalue.toFloat();
                      //Serial.print("strvalue = ");Serial.println(strvalue);
                      //Serial.print("intp = ");Serial.println(intp);
                      if (intp > intReinitPZEMpuissanceSolaireMaxToday_W) {
                        intReinitPZEMpuissanceSolaireMaxToday_W = intp;
                        strHeurePZEMpuissanceSolaireMaxToday = String(abscissecourbe / 2) + "h";
                      }
                    }
                    if (posXouY == 7) {  //puissancemaxlinky
                      int intp = 1000 * strvalue.toFloat();
                      //Serial.print("strvalue = ");Serial.println(strvalue);
                      //Serial.print("intp = ");Serial.println(intp);
                      if (intp > intReinitPuissanceLinkyMaxToday_W) {
                        intReinitPuissanceLinkyMaxToday_W = intp;
                        strHeurePuissanceLinkyMaxToday = String(abscissecourbe / 2) + "h";
                      }
                    }
                    if (posXouY == 8) {  //puissanceMin05linky
                      int intp = 1000 * strvalue.toFloat();
                      //Serial.print("strvalue = ");Serial.println(strvalue);
                      //Serial.print("intp = ");Serial.println(intp);
                      if (intp > intReinitPuissanceLinkyMin05Today_W) {
                        intReinitPuissanceLinkyMin05Today_W = intp;
                      }
                    }
                  }
                  if (posXouY == NBCoordY) {
                    abscissecourbe++;  //abscisse suivante attendue on a récupéré toutes les valeurs
                  }
                  //Serial.print("$abscissecourbe = ");Serial.println(abscissecourbe);
                }
              }
              posXouY++;
            }
            strvalue = "";
            break;
          case 4:  //data fin après @4 (pour jour ou mois ou an)
            if (strvalue == "@5") {
              ContinuerLecture = false;
            } else {
              if (indexb4 < nbElementsDatasFinAlireIndex4) {
                strDatasFinIndex4[indexb4] = strvalue;
                indexb4 += 1;
              }
            }
            break;
        }       //end switch
      } else {  //on continue de lire la ligne
        strvalue += ch;
      }
    }  //end while( (file.available()) and (ContinuerLecture) )
    file.close();
    //----------------------------------------------------------------
    if (!isOnlyRecupPowerMaxTodayAtStartup) {
      //calcul des DatasFin en fichier OU à l'instant T si DeltaGraph=0
      float floatPZEMpuissanceSolaireMaxAMJ_KW, floatPuissanceLinkyMaxAMJ_KW, floatPuissanceLinkyMin05AMJ_KW;
      String strPZEMpuissanceSolaireMaxAMJ_KW, strPuissanceLinkyMaxAMJ_KW, strPuissanceLinkyMin05AMJ_KW;
      String strHeurePZEMpuissanceSolaireMaxAMJ, strHeurePuissanceLinkyMaxAMJ, strHeurePuissanceLinkyMin05AMJ;
      //
      bool isPeriodeActuelle = ((typechemin == 1) and (DeltaAnGraph == 0));
      isPeriodeActuelle = ((isPeriodeActuelle) or ((typechemin == 3) and (DeltaMoisGraph == 0)));
      isPeriodeActuelle = ((isPeriodeActuelle) or ((typechemin == 5) and (DeltaJoursGraph == 0)));
      //**********************************************************************************************************
      //FABRICATION DES STRING COURBES
      //ON COMPLETE LES COURBES : ON AJOUTE LA PERIODE EN COURS COMME DERNIERE ABSCISSE (MODES MOIS ET AN)
      //SI LA COURBE EST AN/MOIS/JOUR ACTUEL
      bool boolAjoutDataEnCours = true;
      if (isPeriodeActuelle) {
        switch (typechemin) {
          case 1:                     //datas  an
            CALCUL_Periode(3, true);  //MOIS en cours
            break;
          case 3:                     //datas  mois
            CALCUL_Periode(5, true);  //Jour en cours
            break;
          case 5:  //datas  jour
            //on ne rajoute pas le H2
            boolAjoutDataEnCours = false;
            break;
        }  //end switch (typechemin)
        if (boolAjoutDataEnCours) {
          int X = abscissecourbe;
          strCoordonneesFromSD[X][0] = String(X);                 //valeur de l'abscisse
          strCoordonneesFromSD[X][1] = "null";                    //valeurs Y PicSolaire
          strCoordonneesFromSD[X][2] = strProdSolairePeriodekWh;  //valeurs Y ProdSolaire
          strCoordonneesFromSD[X][3] = strInjectionPeriodekWh;    //valeurs Y Injection
          strCoordonneesFromSD[X][4] = strConsoHomePeriodekWh;    //valeurs Y ConsoHome
          strCoordonneesFromSD[X][5] = strConsoLinkyPeriodekWh;   //valeurs Y ConsoLinky
          strCoordonneesFromSD[X][6] = strAutoConsoPeriodekWh;    //valeurs Y AutoConso
          abscissecourbe++;
        }
      } else {
        //periode passée, toutes les données courbes sont dans le fichier
      }
      //=========================================================
      //on fini de compléter par des null
      for (int abs = abscissecourbe; abs <= 48; abs++) {
        strCoordonneesFromSD[abs][0] = String(abs);  //valeur de l'abscisse
        for (int coo = 1; coo <= NBCoordY; coo++) {
          strCoordonneesFromSD[abs][coo] = "null";  //valeurs Y
        }
      }
      //=========================================================
      // DEBUG CONTROLE
      /*
            for (int i = 0; i <= 48 ; i++) {
                for (int j = 0; j <= 7 ; j++) {
                    Serial.print("strCoordonneesFromSD[" + String(i) + "][" + String(j) + "] = ");Serial.println(strCoordonneesFromSD[i][j]); 
                }
            }
            */
      //==============================================================
      //Serial.println("--- construction Courbes ----------");
      for (int c = 1; c <= NBCourbesAfabriquer; c++) {
        strCourbeX[c] = "";  //raz courbe initiale vide
      }
      // FABRICATION DES COURBES
      for (int abs = 0; abs <= 48; abs++) {
        for (int c = 1; c <= NBCourbesAfabriquer; c++) {
          if (c == 7) {
            strCourbeX[7] += strCoordonneesFromSD[abs][6];  //courbe AutoProd copiée de AutoConso
          } else if (c <= 3) {                              //en positif courbes 1pic/2prodsolaire/3injection
            strCourbeX[c] += strCoordonneesFromSD[abs][c];
          } else {  // en negatif courbes 4/5/6 = consohome/consolinky/autoconso
            strvalue = strCoordonneesFromSD[abs][c];
            if (strvalue == "null") {
              strCourbeX[c] += strvalue;
            } else {
              strCourbeX[c] += "-" + strvalue;
            }
          }
          if (abs < 48) { strCourbeX[c] += ","; }  //valeurs séparées par des virgules sauf la dernière
        }
      }
      //***************************************************
      // regroupement des courbes en un seul str
      strCourbeAMJ = strNomFichier + "$";
      for (int c = 1; c <= NBCourbesAfabriquer; c++) {
        //Serial.print("strCourbeX[");Serial.print(c);Serial.println("]=" + strCourbeX[c]);
        strCourbeAMJ += strCourbeX[c] + "$";
      }
      //========================================================================================================
      //AJOUT DES DATAS FIN
      strCourbeAMJ += "£";
      if (isPeriodeActuelle) {
        //on calcule les datafin à l'instant T
        switch (typechemin) {
          case 1:  //datas  an
            floatPZEMpuissanceSolaireMaxAMJ_KW = -1;
            floatPuissanceLinkyMaxAMJ_KW = -1;
            floatPuissanceLinkyMin05AMJ_KW = -1;
            strPZEMpuissanceSolaireMaxAMJ_KW = "";
            strPuissanceLinkyMaxAMJ_KW = "";
            strPuissanceLinkyMin05AMJ_KW = "";
            strHeurePZEMpuissanceSolaireMaxAMJ = "";
            strHeurePuissanceLinkyMaxAMJ = "";
            CALCUL_Periode(1, true);
            break;
          case 3:  //datas  mois
            floatPZEMpuissanceSolaireMaxAMJ_KW = -1;
            floatPuissanceLinkyMaxAMJ_KW = -1;
            floatPuissanceLinkyMin05AMJ_KW = -1;
            strPZEMpuissanceSolaireMaxAMJ_KW = "";
            strPuissanceLinkyMaxAMJ_KW = "";
            strPuissanceLinkyMin05AMJ_KW = "";
            strHeurePZEMpuissanceSolaireMaxAMJ = "";
            strHeurePuissanceLinkyMaxAMJ = "";
            CALCUL_Periode(3, true);
            break;
          case 5:  //datas  jour
            floatPZEMpuissanceSolaireMaxAMJ_KW = strPZEMpuissanceSolaireMaxToday_W.toFloat() / 1000;
            floatPuissanceLinkyMaxAMJ_KW = strPuissanceLinkyMaxToday_W.toFloat() / 1000;
            floatPuissanceLinkyMin05AMJ_KW = strPuissanceLinkyMin05Today_W.toFloat() / 1000;
            ;
            strPZEMpuissanceSolaireMaxAMJ_KW = String(floatPZEMpuissanceSolaireMaxAMJ_KW);
            strPuissanceLinkyMaxAMJ_KW = String(floatPuissanceLinkyMaxAMJ_KW);
            strPuissanceLinkyMin05AMJ_KW = String(floatPuissanceLinkyMin05AMJ_KW);
            strHeurePZEMpuissanceSolaireMaxAMJ = strHeurePZEMpuissanceSolaireMaxToday;
            strHeurePuissanceLinkyMaxAMJ = strHeurePuissanceLinkyMaxToday;
            CALCUL_Periode(5, true);
            break;
        }  //end switch (typechemin)
        //------------------------------------------------
        strCourbeAMJ += strPZEMpuissanceSolaireMaxAMJ_KW + "$" + strProdSolairePeriodekWh + "$" + strInjectionPeriodekWh + "$";
        strCourbeAMJ += strConsoHomePeriodekWh + "$" + strConsoLinkyPeriodekWh + "$" + strAutoConsoPeriodekWh + "$";
        strCourbeAMJ += strPuissanceLinkyMaxAMJ_KW + "$";
        strCourbeAMJ += strPuissanceLinkyMin05AMJ_KW + "$";
        strCourbeAMJ += strHeurePZEMpuissanceSolaireMaxAMJ + "$" + strHeurePuissanceLinkyMaxAMJ + "$";
      } else {
        //les datafin sont récupérées du fichier
        for (int i = 0; i < nbElementsDatasFinAlireIndex4; i++) { strCourbeAMJ += strDatasFinIndex4[i] + "$"; }
      }
      //***************************************************************************************************************
      //Serial.print("strCourbeAMJ=");Serial.println(strCourbeAMJ);
    }  // end if (!isOnlyRecupPowerMaxTodayAtStartup)
  }    //end if(!file){
       //unsigned long TimeRecupDatasFichier2 = micros();
       //Serial.print("RecupDatasGraph->");Serial.print(TimeRecupDatasFichier2 - TimeRecupDatasFichier1 );Serial.println(" micro secondes");
}  // END RecupDatasGraph


void CALCUL_Periode(int typeperiodecalcul, bool isperiodeencours) {  //isperiodeencours = false => calcul période Achevée
  float floatAutoConsoPeriodekWh, floatConsoHomePeriodekWh;
  float floatConsoLinkyPeriodekWh, floatInjectionPeriodekWh, floatProdSolairePeriodekWh;
  String strIndexPZEMkWh_DebutPeriode, strIndexTicEAST_DebutPeriode, strIndexTicEAIT_DebutPeriode;
  String strIndexPZEMkWh_FinPeriode, strIndexTicEAST_FinPeriode, strIndexTicEAIT_FinPeriode;
  //---------DEBUT PERIODE--------------------------------------
  switch (typeperiodecalcul) {
    case 1:  //datas  AN EN COURS
      strIndexPZEMkWh_DebutPeriode = strIndexPZEMkWh_DebutAn;
      strIndexTicEAST_DebutPeriode = strIndexTicEAST_DebutAn;
      strIndexTicEAIT_DebutPeriode = strIndexTicEAIT_DebutAn;
      break;
    case 3:  //datas  MOIS EN COURS
      strIndexPZEMkWh_DebutPeriode = strIndexPZEMkWh_DebutMois;
      strIndexTicEAST_DebutPeriode = strIndexTicEAST_DebutMois;
      strIndexTicEAIT_DebutPeriode = strIndexTicEAIT_DebutMois;
      break;
    case 5:  //datas  JOUR EN COURS
      strIndexPZEMkWh_DebutPeriode = strIndexPZEMkWh_DebutJour;
      strIndexTicEAST_DebutPeriode = strIndexTicEAST_DebutJour;
      strIndexTicEAIT_DebutPeriode = strIndexTicEAIT_DebutJour;
      break;
  }  //end switch (typechemin)
  //---------FIN PERIODE--------------------------------------
  if (isperiodeencours) {
    strIndexPZEMkWh_FinPeriode = strIndexPZEMkWh;  //INDEX ACTUELS !
    strIndexTicEAST_FinPeriode = strIndexTicEAST;
    strIndexTicEAIT_FinPeriode = strIndexTicEAIT;
  } else {
    switch (typeperiodecalcul) {
      case 1:  //datas  AN EN COURS
        strIndexPZEMkWh_FinPeriode = strIndexPZEMkWh_FinAn;
        strIndexTicEAST_FinPeriode = strIndexTicEAST_FinAn;
        strIndexTicEAIT_FinPeriode = strIndexTicEAIT_FinAn;
        break;
      case 3:  //datas  MOIS EN COURS
        strIndexPZEMkWh_FinPeriode = strIndexPZEMkWh_FinMois;
        strIndexTicEAST_FinPeriode = strIndexTicEAST_FinMois;
        strIndexTicEAIT_FinPeriode = strIndexTicEAIT_FinMois;
        break;
      case 5:  //datas  JOUR EN COURS
        strIndexPZEMkWh_FinPeriode = strIndexPZEMkWh_FinJour;
        strIndexTicEAST_FinPeriode = strIndexTicEAST_FinJour;
        strIndexTicEAIT_FinPeriode = strIndexTicEAIT_FinJour;
        break;
    }  //end switch (typechemin)
  }    //end if (periodeencours)
  //============CALCULS===========================================
  floatProdSolairePeriodekWh = (strIndexPZEMkWh_FinPeriode.toFloat() - strIndexPZEMkWh_DebutPeriode.toFloat());
  floatConsoLinkyPeriodekWh = (strIndexTicEAST_FinPeriode.toFloat() - strIndexTicEAST_DebutPeriode.toFloat()) / 1000;
  floatInjectionPeriodekWh = (strIndexTicEAIT_FinPeriode.toFloat() - strIndexTicEAIT_DebutPeriode.toFloat()) / 1000;
  //
  if (floatProdSolairePeriodekWh < 0.00) {
    floatProdSolairePeriodekWh = -1;  //erreur
    floatAutoConsoPeriodekWh = -1;
    floatConsoHomePeriodekWh = -1;
  } else {
    floatAutoConsoPeriodekWh = floatProdSolairePeriodekWh - floatInjectionPeriodekWh;  //solaire - injection
    floatConsoHomePeriodekWh = floatAutoConsoPeriodekWh + floatConsoLinkyPeriodekWh;   //autoconso + linky
  }
  //
  if (typeperiodecalcul != 5) {
    int intProdSolairePeriodekWh = floatProdSolairePeriodekWh;
    int intConsoLinkyPeriodekWh = floatConsoLinkyPeriodekWh;
    int intInjectionPeriodekWh = floatInjectionPeriodekWh;
    int intAutoConsoPeriodekWh = floatAutoConsoPeriodekWh;
    int intConsoHomePeriodekWh = floatConsoHomePeriodekWh;
    strProdSolairePeriodekWh = String(intProdSolairePeriodekWh);
    strConsoLinkyPeriodekWh = String(intConsoLinkyPeriodekWh);
    strInjectionPeriodekWh = String(intInjectionPeriodekWh);
    strAutoConsoPeriodekWh = String(intAutoConsoPeriodekWh);
    strConsoHomePeriodekWh = String(intConsoHomePeriodekWh);
  } else {
    strProdSolairePeriodekWh = String(floatProdSolairePeriodekWh);
    strConsoLinkyPeriodekWh = String(floatConsoLinkyPeriodekWh);
    strInjectionPeriodekWh = String(floatInjectionPeriodekWh);
    strAutoConsoPeriodekWh = String(floatAutoConsoPeriodekWh);
    strConsoHomePeriodekWh = String(floatConsoHomePeriodekWh);
  }
}  //end CALCUL_Periode (int typeperiodecalcul, bool isperiodeencours)


void CALCUL_JourAcheve() {
  CALCUL_Periode(5, false);  //JOUR periode Achevée
  floatPZEMpuissanceSolaireMaxJourAcheve_KW = strPZEMpuissanceSolaireMaxJourAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMaxJourAcheve_KW = strPuissanceLinkyMaxJourAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMin05JourAcheve_KW = strPuissanceLinkyMin05JourAcheve_W.toFloat() / 1000;
  strPZEMpuissanceSolaireMaxJourAcheve_KW = String(floatPZEMpuissanceSolaireMaxJourAcheve_KW);
  strPuissanceLinkyMaxJourAcheve_KW = String(floatPuissanceLinkyMaxJourAcheve_KW);
  strPuissanceLinkyMin05JourAcheve_KW = String(floatPuissanceLinkyMin05JourAcheve_KW);
  strConsoLinkyHPJourAchevekWh = String((MemoH22strIndexTicEAST.toFloat() - MemoH6strIndexTicEAST.toFloat()) / 1000);
}


void CALCUL_MoisAcheve() {
  CALCUL_Periode(3, false);  //MOIS periode Achevée
  floatPZEMpuissanceSolaireMaxMoisAcheve_KW = strPZEMpuissanceSolaireMaxMoisAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMaxMoisAcheve_KW = strPuissanceLinkyMaxMoisAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMin05MoisAcheve_KW = strPuissanceLinkyMin05MoisAcheve_W.toFloat() / 1000;
  strPZEMpuissanceSolaireMaxMoisAcheve_KW = String(floatPZEMpuissanceSolaireMaxMoisAcheve_KW);
  strPuissanceLinkyMaxMoisAcheve_KW = String(floatPuissanceLinkyMaxMoisAcheve_KW);
  strPuissanceLinkyMin05MoisAcheve_KW = String(floatPuissanceLinkyMin05MoisAcheve_KW);
}


void CALCUL_AnAcheve() {
  CALCUL_Periode(1, false);  //AN periode Achevée
  floatPZEMpuissanceSolaireMaxAnAcheve_KW = strPZEMpuissanceSolaireMaxAnAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMaxAnAcheve_KW = strPuissanceLinkyMaxAnAcheve_W.toFloat() / 1000;
  floatPuissanceLinkyMin05AnAcheve_KW = strPuissanceLinkyMin05AnAcheve_W.toFloat() / 1000;
  strPZEMpuissanceSolaireMaxAnAcheve_KW = String(floatPZEMpuissanceSolaireMaxAnAcheve_KW);
  strPuissanceLinkyMaxAnAcheve_KW = String(floatPuissanceLinkyMaxMoisAcheve_KW);
  strPuissanceLinkyMin05AnAcheve_KW = String(floatPuissanceLinkyMin05MoisAcheve_KW);
}


void split(String str, String *Pt_Tabstr) {
  //Serial.print("SPLIT//");Serial.println(str);
  int i = 0;
  while (str.length() > 0) {
    int index = str.indexOf(';');
    //Serial.print("index=");Serial.println(index);
    if (index == -1) {
      Pt_Tabstr[i] = str;
      //Serial.print("Pt_Tabstr[");Serial.print(i);Serial.print("]=");Serial.println(Pt_Tabstr[i]);
      i++;  //donne le nombre de split à la fin
      return;
    } else {
      Pt_Tabstr[i] = str.substring(0, index);
      //Serial.print("Pt_Tabstr[");Serial.print(i);Serial.print("]=");Serial.println(Pt_Tabstr[i]);
      i++;
      str = str.substring(index + 1);
      //Serial.print("str=");Serial.println(str);
    }
  }
}  //END split()



void SaveToFile(String strNomFichier, String strToStock, int typechemin, String strOnlySiCreation) {
  unsigned long TimeRecupDatasFichier1 = micros();
  //----- chemin fichier ----------------------------
  //Serial.print("SaveToFile strNomFichier=");Serial.println(strNomFichier);
  String strCheminFichier = CalcChemin(strNomFichier, typechemin);
  int ArrayLength = strCheminFichier.length() + 1;  //The +1 is for the 0x00h Terminator
  char chararrayCheminFichier[ArrayLength];
  strCheminFichier.toCharArray(chararrayCheminFichier, ArrayLength);
  //Serial.print("SaveToFile chararrayCheminFichier=");Serial.println(chararrayCheminFichier);
  //-------------------------------------------------
  ArrayLength = strGlobalCalcChemin_Repertoire.length() + 1;  //The +1 is for the 0x00h Terminator
  char charRep[ArrayLength];
  strGlobalCalcChemin_Repertoire.toCharArray(charRep, ArrayLength);
  //-------------------------------------------------
  createDir(SD, charRep);
  if (existFile(SD, chararrayCheminFichier)) {
    //on ajoute le point
    ArrayLength = strToStock.length() + 1;  //The +1 is for the 0x00h Terminator
    char data[ArrayLength];
    strToStock.toCharArray(data, ArrayLength);
    appendFile(SD, chararrayCheminFichier, data);
  } else {  //on crée le fichier avec le point
    String strTot = strOnlySiCreation + strToStock;
    ArrayLength = strTot.length() + 1;  //The +1 is for the 0x00h Terminator
    char data[ArrayLength];
    strTot.toCharArray(data, ArrayLength);
    writeFile(SD, chararrayCheminFichier, data);
  }
  IsBesoinResynchro = true;
  //
  unsigned long TimeRecupDatasFichier2 = micros();
  //Serial.print("SaveToFile->");Serial.print(TimeRecupDatasFichier2 - TimeRecupDatasFichier1 );Serial.println(" micro secondes");
}  //END SaveToFile( String strNomFichier , String strToStock )


void StockageDebutJour() {
  //Serial.print(">>>StockageDebutJour() "); Serial.print(strNomFichierToday); Serial.print( " strIndexPZEMkWh_DebutJourNew="); Serial.println(strIndexPZEMkWh_DebutJourNew);
  String strToStock;
  strToStock = "@1\r\n";
  strToStock += strDateTimeToday + LFCR;
  strToStock += strIndexPZEMkWh_DebutJourNew + LFCR;
  strToStock += strIndexTicEAST_DebutJourNew + LFCR;
  strToStock += strIndexTicEAIT_DebutJourNew + LFCR;
  SaveToFile(strNomFichierToday, strToStock, 6, "");  //voir String CalcChemin
}  // END StockageDebutJour()


void AjoutStockageDebutJour(String str) {
  //Serial.print(">>>AjoutStockageDebutJour() "); Serial.print(strNomFichierToday); Serial.print( " str="); Serial.println(str);
  String strToStock = str + LFCR;
  SaveToFile(strNomFichierToday, strToStock, 6, "");
}

void StockageH2(int indexH2) {  //de 0 à 47  pas 48 !
  //Serial.print("StockageH2() indexH2="); Serial.print(indexH2); Serial.println(" / ");
  //bool calcHomePossible;
  float floatProdSolaireH2kW, floatConsoLinkyH2kW, floatInjectionH2kW, floatAutoConsoH2kW, floatConsoHomeH2kW;
  String strProdSolaireH2kW, strConsoLinkyH2kW, strInjectionH2kW, strAutoConsoH2kW, strConsoHomeH2kW;
  //================================== CALCULS H2 =======================================================
  floatConsoLinkyH2kW = strIndexTicCCASN.toFloat() / 1000;
  floatInjectionH2kW = strIndexTicCCAIN.toFloat() / 1000;
  if (strIndexPZEMkWh_DebutH2 == "") {
    //il y a eu un redémarrage, donnée précédente perdue, calcul impossible
    floatProdSolaireH2kW = 0;
    floatAutoConsoH2kW = 0;
    floatConsoHomeH2kW = 0;
  } else {
    floatProdSolaireH2kW = 2 * (strIndexPZEMkWh_FinH2.toFloat() - strIndexPZEMkWh_DebutH2.toFloat());
    floatAutoConsoH2kW = (floatProdSolaireH2kW - floatInjectionH2kW);  //solaire - injection
    floatConsoHomeH2kW = (floatAutoConsoH2kW + floatConsoLinkyH2kW);   //autoconso + linky
  }
  if (floatProdSolaireH2kW < 0.0) {
    floatProdSolaireH2kW = -1;  //erreur
    floatAutoConsoH2kW = -1;
    floatConsoHomeH2kW = -1;
  }
  strProdSolaireH2kW = String(floatProdSolaireH2kW);
  strConsoLinkyH2kW = String(floatConsoLinkyH2kW);
  strInjectionH2kW = String(floatInjectionH2kW);
  strAutoConsoH2kW = String(floatAutoConsoH2kW);
  strConsoHomeH2kW = String(floatConsoHomeH2kW);
  float floatMemoH2PZEMpuissanceSolaireMaxH2_KW = strMemoH2PZEMpuissanceSolaireMaxH2_W.toFloat() / 1000;
  String strMemoH2PZEMpuissanceSolaireMaxH2_KW = String(floatMemoH2PZEMpuissanceSolaireMaxH2_KW);
  float floatMemoH2PuissanceLinkyMaxH2_KW = strMemoH2PuissanceLinkyMaxH2_W.toFloat() / 1000;
  String strMemoH2PuissanceLinkyMaxH2_KW = String(floatMemoH2PuissanceLinkyMaxH2_KW);
  float floatMemoH2PuissanceLinkyMin05H2_KW = strMemoH2PuissanceLinkyMin05H2_W.toFloat() / 1000;
  String strMemoH2PuissanceLinkyMin05H2_KW = String(floatMemoH2PuissanceLinkyMin05H2_KW);
  //========================================================================================================
  //========l'index sera rajouté en tete du String plus loin cause index 48 = 0
  String strToStock = "";
  strToStock += strMemoH2PZEMpuissanceSolaireMaxH2_KW + ";";  //C1
  strToStock += strProdSolaireH2kW + ";";
  strToStock += strInjectionH2kW + ";";  //c3
  strToStock += strConsoHomeH2kW + ";";
  strToStock += strConsoLinkyH2kW + ";";  //c5
  strToStock += strAutoConsoH2kW + ";";
  strToStock += strMemoH2PuissanceLinkyMaxH2_KW + ";";
  strToStock += strMemoH2PuissanceLinkyMin05H2_KW + ";";
  strToStock += strNumTarifHorsTempo + ";";  //forçage ex tarif tempo HP rouge = base
  strToStock += "9;";
  strToStock += strIndexPZEMkWh_DebutH2 + ";";
  strToStock += strIndexPZEMkWh_FinH2 + ";";
  strToStock += strIndexTicEAST_DebutH2 + ";";
  strToStock += strIndexTicEAST_FinH2 + ";";
  strToStock += strIndexTicEAIT_DebutH2 + ";";
  strToStock += strIndexTicEAIT_FinH2 + ";";
  strToStock += "0\r\n";  //PAS DE ; APRES LE DERNIER ELEMENT !!!!!!!!!!!!!!!!!!!!!
  //========================================================================================================
  String strToStock047Today = String(indexH2) + ";" + strToStock;
  SaveToFile(strNomFichierToday, strToStock047Today, 5, "@2\r\n");  //voir String CalcChemin
  if (indexH2 == 0) {
    String strToStock48JourAcheve = "48;" + strToStock;
    SaveToFile(strNomFichierJourAcheve, strToStock48JourAcheve, 5, "@2\r\n");  //voir String CalcChemin
  }
}  // END StockageH2etDebutJour()


void StockageJourAcheve() {
  String strToStock;
  //================================== =======================================================
  CALCUL_JourAcheve();
  //================================== =======================================================
  strToStock = "@4\r\n";
  strToStock += strPZEMpuissanceSolaireMaxJourAcheve_KW + LFCR;
  strToStock += strProdSolairePeriodekWh + LFCR;
  strToStock += strInjectionPeriodekWh + LFCR;
  strToStock += strConsoHomePeriodekWh + LFCR;
  strToStock += strConsoLinkyPeriodekWh + LFCR;
  strToStock += strAutoConsoPeriodekWh + LFCR;
  strToStock += strPuissanceLinkyMaxJourAcheve_KW + LFCR;
  strToStock += strPuissanceLinkyMin05JourAcheve_KW + LFCR;
  strToStock += strHeurePZEMpuissanceSolaireMaxJourAcheve + LFCR;
  strToStock += strHeurePuissanceLinkyMaxJourAcheve + LFCR;
  strToStock += "@5\r\n";
  strToStock += strNumTarifHorsTempo + LFCR;  // ex tarif tempo
  strToStock += strConsoLinkyHPJourAchevekWh + LFCR;
  strToStock += strIndexPZEMkWh_DebutJour + LFCR;
  strToStock += strIndexPZEMkWh_FinJour + LFCR;
  strToStock += strIndexTicEAST_DebutJour + LFCR;
  strToStock += strIndexTicEAST_FinJour + LFCR;
  strToStock += strIndexTicEAIT_DebutJour + LFCR;
  strToStock += strIndexTicEAIT_FinJour + LFCR;
  strToStock += MemoH6strIndexTicEAST + LFCR;
  strToStock += MemoH22strIndexTicEAST + LFCR;
  strToStock += String(IsCompletJourAcheve) + LFCR;
  strToStock += "0\r\n";
  SaveToFile(strNomFichierJourAcheve, strToStock, 5, "");
}  //END StockagJourAcheve


void StockageDebutMois() {
  //Serial.print(">>>StockageDebutMois() ");
  String strToStock;
  strToStock = "@1\r\n";
  strToStock += strDateTimeToday + LFCR;
  strToStock += strIndexPZEMkWh_DebutMoisNew + LFCR;
  strToStock += strIndexTicEAST_DebutMoisNew + LFCR;
  strToStock += strIndexTicEAIT_DebutMoisNew + LFCR;
  SaveToFile(strNomFichierToday, strToStock, 4, "");  //voir String CalcChemin
}  // END StockageDebutMois()


void StockageJourDansMois() {  //m^mes chiffres que StockageJourAcheve ()
  //Serial.println("*******************StockageJourDansMois()************************** ");
  //Serial.println(strNomFichierJourAcheve); //Serial.print( " strIndexPZEMkWh_DebutJourNew="); Serial.println(strIndexPZEMkWh_DebutJourNew);
  String strToStock;
  //================================== =======================================================
  //CALCUL_JourAcheve(); //inutile si StockageJourAcheve() est appelé juste avant, on reprend les chiffres
  //================================== =======================================================
  strToStock = "";
  strToStock += strNomFichierJourAcheve.substring(8, 10) + ";";  //le numjour
  strToStock += strPZEMpuissanceSolaireMaxJourAcheve_KW + ";";
  strToStock += strProdSolairePeriodekWh + ";";
  strToStock += strInjectionPeriodekWh + ";";
  strToStock += strConsoHomePeriodekWh + ";";
  strToStock += strConsoLinkyPeriodekWh + ";";
  strToStock += strAutoConsoPeriodekWh + ";";
  strToStock += strPuissanceLinkyMaxJourAcheve_KW + ";";
  strToStock += strPuissanceLinkyMin05JourAcheve_KW + ";";
  strToStock += strNumTarifHorsTempo + ";";  //forçage ex tarif tempo HP rouge = base   // ex tarif tempo
  strToStock += strConsoLinkyHPJourAchevekWh + ";";
  strToStock += strIndexPZEMkWh_DebutJour + ";";
  strToStock += strIndexPZEMkWh_FinJour + ";";
  strToStock += strIndexTicEAST_DebutJour + ";";
  strToStock += strIndexTicEAST_FinJour + ";";
  strToStock += strIndexTicEAIT_DebutJour + ";";
  strToStock += strIndexTicEAIT_FinJour + ";";
  strToStock += MemoH6strIndexTicEAST + ";";
  strToStock += MemoH22strIndexTicEAST + ";";
  strToStock += String(IsCompletJourAcheve) + ";";
  strToStock += strNomFichierJourAcheve.substring(8, 10) + "/" + strNomFichierJourAcheve.substring(5, 7) + "/" + strNomFichierJourAcheve.substring(0, 4) + ";";  //   jj/mm/aaa
  strToStock += strHeurePZEMpuissanceSolaireMaxJourAcheve + ";";
  strToStock += strHeurePuissanceLinkyMaxJourAcheve + ";";
  strToStock += "0\r\n";                                         //PAS DE ; APRES LE DERNIER ELEMENT !!!!!!!!!!!!!!!!!!!!!
  SaveToFile(strNomFichierJourAcheve, strToStock, 3, "@2\r\n");  //voir String CalcChemin
}  // end StockageJourDansMois()



void StockageMoisAcheve() {
  String strToStock;
  //================================== =======================================================
  CALCUL_MoisAcheve();
  //================================== =======================================================
  strToStock = "@4\r\n";
  strToStock += strPZEMpuissanceSolaireMaxMoisAcheve_KW + LFCR;
  strToStock += strProdSolairePeriodekWh + LFCR;
  strToStock += strInjectionPeriodekWh + LFCR;
  strToStock += strConsoHomePeriodekWh + LFCR;
  strToStock += strConsoLinkyPeriodekWh + LFCR;
  strToStock += strAutoConsoPeriodekWh + LFCR;
  strToStock += strPuissanceLinkyMaxMoisAcheve_KW + LFCR;
  strToStock += strPuissanceLinkyMin05MoisAcheve_KW + LFCR;
  strToStock += LFCR;
  strToStock += LFCR;
  strToStock += "@5\r\n";
  strToStock += strIndexPZEMkWh_DebutMois + LFCR;
  strToStock += strIndexPZEMkWh_FinMois + LFCR;
  strToStock += strIndexTicEAST_DebutMois + LFCR;
  strToStock += strIndexTicEAST_FinMois + LFCR;
  strToStock += strIndexTicEAIT_DebutMois + LFCR;
  strToStock += strIndexTicEAIT_FinMois + LFCR;
  strToStock += String(IsCompletMoisAcheve) + LFCR;
  strToStock += "0\r\n";
  SaveToFile(strNomFichierJourAcheve, strToStock, 3, "");  //voir String CalcChemin
}  //END StockageMoisAcheve

void StockageMoisDansAn() {
  //Serial.println("*******************StockageMoisDansAn()************************** ");
  String strToStock;
  //================================== =======================================================
  //CALCUL_MoisAcheve(); //inutile si StockageMoisAcheve() est appelé juste avant, on reprend les chiffres
  //================================== =======================================================
  strToStock = "";
  strToStock += strNomFichierJourAcheve.substring(5, 7) + ";";  //le nummois
  strToStock += strPZEMpuissanceSolaireMaxMoisAcheve_KW + ";";
  strToStock += strProdSolairePeriodekWh + ";";
  strToStock += strInjectionPeriodekWh + ";";
  strToStock += strConsoHomePeriodekWh + ";";
  strToStock += strConsoLinkyPeriodekWh + ";";
  strToStock += strAutoConsoPeriodekWh + ";";
  strToStock += strPuissanceLinkyMaxMoisAcheve_KW + ";";
  strToStock += strPuissanceLinkyMin05MoisAcheve_KW + ";";
  strToStock += "6;";
  strToStock += "9;";
  strToStock += strIndexPZEMkWh_DebutMois + ";";
  strToStock += strIndexPZEMkWh_FinMois + ";";
  strToStock += strIndexTicEAST_DebutMois + ";";
  strToStock += strIndexTicEAST_FinMois + ";";
  strToStock += strIndexTicEAIT_DebutMois + ";";
  strToStock += strIndexTicEAIT_FinMois + ";";
  strToStock += String(IsCompletMoisAcheve) + ";";
  strToStock += strNomFichierJourAcheve.substring(0, 4) + "-" + strNomFichierJourAcheve.substring(5, 7) + ";";  //   aaaa-jj
  strToStock += "0\r\n";                                                                                        //PAS DE ; APRES LE DERNIER ELEMENT !!!!!!!!!!!!!!!!!!!!!
  SaveToFile(strNomFichierJourAcheve, strToStock, 1, "@2\r\n");                                                 //voir String CalcChemin
}  //END StockageMoisDansAn


void StockageDebutAn() {
  //Serial.print(">>>StockageDebutAn() ");
  String strToStock;
  strToStock = "@1\r\n";
  strToStock += strDateTimeToday + LFCR;
  strToStock += strIndexPZEMkWh_DebutAnNew + LFCR;
  strToStock += strIndexTicEAST_DebutAnNew + LFCR;
  strToStock += strIndexTicEAIT_DebutAnNew + LFCR;
  SaveToFile(strNomFichierToday, strToStock, 2, "");  //voir CalcChemin
}  // END StockageDebutAn()



void StockageAnAcheve() {
  String strToStock;
  //================================== =======================================================
  CALCUL_AnAcheve();
  //================================== =======================================================
  strToStock = "@4\r\n";
  strToStock += strPZEMpuissanceSolaireMaxAnAcheve_KW + LFCR;
  strToStock += strProdSolairePeriodekWh + LFCR;
  strToStock += strInjectionPeriodekWh + LFCR;
  strToStock += strConsoHomePeriodekWh + LFCR;
  strToStock += strConsoLinkyPeriodekWh + LFCR;
  strToStock += strAutoConsoPeriodekWh + LFCR;
  strToStock += strPuissanceLinkyMaxAnAcheve_KW + LFCR;
  strToStock += strPuissanceLinkyMin05AnAcheve_KW + LFCR;
  strToStock += LFCR;
  strToStock += LFCR;
  strToStock += "@5\r\n";
  strToStock += strIndexPZEMkWh_DebutAn + LFCR;
  strToStock += strIndexPZEMkWh_FinAn + LFCR;
  strToStock += strIndexTicEAST_DebutAn + LFCR;
  strToStock += strIndexTicEAST_FinAn + LFCR;
  strToStock += strIndexTicEAIT_DebutAn + LFCR;
  strToStock += strIndexTicEAIT_FinAn + LFCR;
  strToStock += String(IsCompletAnAcheve) + LFCR;
  strToStock += "0\r\n";
  SaveToFile(strNomFichierJourAcheve, strToStock, 1, "");  //voir String CalcChemin
}  //END StockageAnAcheve


void StockageAnDansSiecle() {

}  // END StockageAnDansSiecle





// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
// WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER WEBSERVER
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


void Calc_IP_ESP_TO_CONNECT() {
  if (IsOnlyFBGPix8 or IsOnlyS23Puce) {
    IP_ESP_TO_CONNECT = ADRESSE_IP_EXTERNE_PA_MOBILE_PERSO;  //Adresse de l'ESP via Point d'Accès
  } else {
    if (strAppelLocal1OuDistant2 == "1") {
      IP_ESP_TO_CONNECT = WiFi.localIP().toString();  //ADRESSE ESP SERVEUR POUR MULTIPAGE
    } else {
      IP_ESP_TO_CONNECT = ADRESSE_IP_EXTERNE_ROUZEIX;
    }
  }
  //Serial.print("IP_ESP_TO_CONNECT=");Serial.println(IP_ESP_TO_CONNECT);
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






//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU NIVEAUX D'EAU
//

void GESTION_IRQ_POMPE() {
  //-------------GESTION IRQ POMPE-------------------------------------------------------
  if (indicIRQPompe) {
    //on regarde si cette nouvelle interruption est au dela du temps antirebond
    if (TempoEcoulee(nowIRQPompe, lastIRQPompe, 1000000)) { NewIRQPompeValidee = true; }
    lastIRQPompe = micros();
    indicIRQPompe = false;
  }  //end if (indicIRQPompe)
  //on vérifie la stabilité du déclenchement = niveau haut toujours présent après 1 seconde
  if (NewIRQPompeValidee) {                               //lorsqu'une nouvelle int est validée
    if (TempoEcoulee(micros(), lastIRQPompe, 1000000)) {  //on attend 1 seconde
      if (digitalRead(PinIRQPompe) == LOW) {              //action pompe toujours active CNY17 passant => 0v
        if (CptIRQPompe < 0) {
          CptIRQPompe = 1;
        } else {
          CptIRQPompe += 1;
        }
        if (CptIRQPompe > 1000) { CptIRQPompe = 999; }
        LaMinutePompe = structDateTimeToday.min;
        NbHeuresLastPompe = 0;
        strLocalTimeLastPompe = strDateTimeToday;
        Serial.print("Déclenchement Pompe : ");
        Serial.println(strLocalTimeLastPompe);
      } else {
        //Serial.println("abandon");
      }  //end if (digitalRead(PinIRQPompe)
      NewIRQPompeValidee = false;
    }  // end if TempoEcoulee
  }    //end if (NewIRQPompeValidee)
}


void CalculNiveauCapteur1() {
  //Serial.println("CalculNiveauCapteur1");
  float tensionref;
  byte indexcapteur = NbCapteurs1;
  TensionCapteur1 = analogRead(PinCapteur1) * 3.3 / 4095;
  do {
    indexcapteur = indexcapteur - 1;
    tensionref = TensionsReference1[indexcapteur];
  } while ((TensionCapteur1 < tensionref) and (indexcapteur > 0));
  //
  if (TensionCapteur1 < tensionref) {  //sortie du while sur tension inférieure au plus petit élément du tableau
    Niveau1 = 0;
    strNiveau1 = "0";
    strAffNiveau1 = "0/" + String(NbCapteurs1) + " (" + strInfoNiveaux1[0] + +" / " + String(TensionCapteur1) + "v)";
  } else {
    Niveau1 = indexcapteur + 1;
    strNiveau1 = String(Niveau1);
    strAffNiveau1 = strNiveau1 + "/" + String(NbCapteurs1) + " (" + strInfoNiveaux1[Niveau1] + " / " + String(TensionCapteur1) + "v)";
  }
  strColorNiveau1 = strColorsNiveaux1[Niveau1];
  strDateTimeTodayMesureCapteur1 = strDateTimeToday;
  //
  switch (Niveau1) {
    case 0:
      ActiverLEDRouge(1);  //1=motif eau pour l'activation led rouge
      EnvoiSMSAlerteEAU(6, true);
      break;
    case 1:
      ActiverLEDRouge(1);  //1=motif eau pour l'activation led rouge
      EnvoiSMSAlerteEAU(6, true);
      break;
    case 2:
      ActiverLEDRouge(1);  //1=motif eau pour l'activation led rouge
      EnvoiSMSAlerteEAU(6, true);
      break;
    default:
      DesactiverLEDRouge(1);  //1=motif eau pour la led rouge
      EnvoiSMSAlerteEAU(7, true);
  }
  //
  if (Niveau1 != Niveau1Prec) {
    PushClientWifiTextArea("Eau niveau " + String(Niveau1), true);
    Niveau1Prec = Niveau1;
  }

}  //END CalculNiveauCapteur1()



// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
// DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS DIVERS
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


//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM
//ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM ALARM

String strPhaseProcessAlarm(int x) {  //x=PhaseProcessAlarm
  String strA;
  switch (x) {
    case 0: strA = "DEMARRAGE"; break;
    case 100: strA = "ALARME : ETAT INCONNU (start)"; break;
    case 110: strA = "ALARME : ETAT INCONNU (bips)"; break;
    case 200: strA = "Commande ALARME OFF attente ack"; break;
    case 210: strA = "ALARME OFF NON confirmée"; break;
    case 220: strA = "ALARME OFF (confirmée)"; break;
    case 270: strA = "Commande ALARME OFF -> FIN DECLENCHEMENT"; break;
    //le bip  de préalarme n'existe pas sur la sirène extérieure
    case 300: strA = "Commande ALARME ON attente ack"; break;
    case 310: strA = "Commande ALARME ON NON confirmée"; break;
    case 320: strA = "ALARME ON - Délai de sortie "; break;
    case 330: strA = "ALARME ON - SURVEILLANCE EN COURS"; break;
    ///////////////////case 331 : strA = "ALARME ON !!! SUSPICION DETECTION"; break; //CE BIP N'EXISTE PAS ?
    case 350: strA = "ALARME ON !!! INTRUSION !!!"; break;
    case 360: strA = "ALARME ON !!! INTRUSION !!! DEMANDE OFF"; break;
    case 370: strA = "ALARME ON !!! FIN DECLENCHEMENT"; break;
    default: strA = "erreur StatutAlarm : ";
  }
  //return String(x) + " " + strA;
  return strA;
}

String strStatutIntrusion(int x) {  //x=intStatutIntrusion
  switch (x) {
    case 0: return ""; break;
    case 28: return "!!! INTRUSION -> ALARME DECLENCHEE !!!" + strDateTimeDeclenchementAlarm; break;
    case 29: return "!!! ALARME FIN DECLENCHEMENT !!!" + strDateTimeDeclenchementAlarm; break;
    case 30: return "!!! ALARME IMMEDIATE sur bouton ON -> pb sirène" + strDateTimeDeclenchementAlarm; break;
    default: return "erreur StatutIntrusion : " + String(x);
  }
}

int DeltaCompteurIRQAlarmTourPrecedent = 0;
int CompteurIRQAlarmTourPrecedent = 0;
bool boolPhaseAttentePulseSuivant = false;
int NbBipRecus = 0;
bool boolDetectionIntrusionAconfirmer = false;
int CompteurPinIRQAlarmeHIGH = 0;
int CompteurPinIRQAlarmeLOW = 0;



void GESTION_ALARM() {  //appelé toutes les 1 secondes
  //détection des bips alarmes et élimination de l'impulsion provoquée par timer pompe
  //Serial.println(CompteurIRQAlarm);
  DeltaCompteurIRQAlarmTourPrecedent = CompteurIRQAlarm - CompteurIRQAlarmTourPrecedent;
  if (DeltaCompteurIRQAlarmTourPrecedent > 0) {  //il s'est (encore) passé quelque chose ... on attend la suite
    CompteurIRQAlarmTourPrecedent = CompteurIRQAlarm;
    boolPhaseAttentePulseSuivant = true;
    //Serial.println("boolPhaseAttentePulseSuivant = true");
  } else {                               //il ne se passe plus rien
    if (boolPhaseAttentePulseSuivant) {  //et on est en attente de la suite => on regarde le resultat
      switch (CompteurIRQAlarm) {
        case 1:
          NbBipRecus = 0;
          //Serial.println("parasite pompe ou détection intrusion ? ");
          boolDetectionIntrusionAconfirmer = true;
          break;
        case 2:
          NbBipRecus = 1;
          break;
        case 6:
          NbBipRecus = 3;
          break;
        case 39:
        case 40:
        case 41:  //bouton OFF après alarme déclenchée
          //Serial.println("bouton OFF après alarme déclenchée");
          NbBipRecus = 999;
          break;
        default:
          NbBipRecus = 0;
          //Serial.println("ERREUR COMPTAGE BIPS");
          MemoCompteurIRQAlarm = CompteurIRQAlarm;
      }  // end switch
      //Serial.print("NbBipRecus = ");
      //Serial.print(NbBipRecus);
      //Serial.print(" / CompteurIRQAlarm = ");
      //Serial.println(CompteurIRQAlarm);
    } else {  //on n'attend rien
      NbBipRecus = 0;
    }
    boolPhaseAttentePulseSuivant = false;
    CompteurIRQAlarm = 0;
    CompteurIRQAlarmTourPrecedent = 0;
  }  //end if (DeltaCompteurIRQAlarm > 0)
  //---------------------------------------------------------
  if (boolDetectionIntrusionAconfirmer) {
    if (digitalRead(PinIRQAlarme) == HIGH) {
      CompteurPinIRQAlarmeHIGH++;
    } else {
      CompteurPinIRQAlarmeLOW++;
    }
    //Serial.print("CompteurPinIRQAlarmeHIGH / LOW  = ");
    //Serial.print(CompteurPinIRQAlarmeHIGH);
    //Serial.print(" / ");
    //Serial.println(CompteurPinIRQAlarmeLOW);
    //-----------------------------------------
    if (CompteurPinIRQAlarmeHIGH == 3) {
      //Serial.println("DEBUT INTRUSION");
      isAlarmeDeclenchee = true;
      //
      secondeDebutDeclenchementAlarme = CompteurSecondesJour;
      strDateTimeDeclenchementAlarm = strDateTimeToday;
      intStatutIntrusion = 28;
      TransitionPhaseProcessAlarm(350, -1, strPhaseProcessAlarm(350), true);
      EnvoiSMSAlarme(2, true); //SMS alarme ON
      NbBipRecus = 0;
    }
    //-----------------------------------------
    if (CompteurPinIRQAlarmeHIGH > 3) {
      //Serial.println("INTRUSION EN COURS");
      isAlarmeDeclenchee = true;
    }
    //-----------------------------------------
    if (CompteurPinIRQAlarmeLOW >= 3) {
      CompteurPinIRQAlarmeHIGH = 0;
      CompteurPinIRQAlarmeLOW = 0;
      boolDetectionIntrusionAconfirmer = false;
      //
      if (isAlarmeDeclenchee) {
        isAlarmeDeclenchee = false;
        //Serial.println("FIN INTRUSION");
        digitalWrite(PinAutorisationSirene, HIGH);  // SIRENE INACTIVE SUR HIGH
        intStatutIntrusion = 29;                    //PushClientWifiTextArea(strStatutIntrusion(intStatutIntrusion),2);
        DelaiDepuisDebutDeclenchementAlarme = CompteurSecondesJour - secondeDebutDeclenchementAlarme;
        //Serial.print("DelaiDepuisDebutDeclenchementAlarme = ");
        //Serial.println(DelaiDepuisDebutDeclenchementAlarme);
        EnvoiSMSAlarme(3, true);  //SMS fin alarme
        //
        if (DelaiDepuisDebutDeclenchementAlarme > 107) {
          //fin déclenchement automatique de 2 minutes
          PushClientWifiTextArea("fin déclenchement automatique de 2 minutes", false);
          TransitionPhaseProcessAlarm(370, -1, strPhaseProcessAlarm(370), false);
        } else {
          // fin prématurée du déclenchement => très probablement un OFF télécommande
          PushClientWifiTextArea("fin déclenchement avant 2 minutes", false);
          TransitionPhaseProcessAlarm(210, -1, strPhaseProcessAlarm(210), false);
        }
      }
    }
  }
  //--------------------------------------------------------------
  if (NbBipRecus > 0) {
    is3bips = (NbBipRecus == 3);
    is1bip = (NbBipRecus == 1);
    isACKOFFpostdeclenchement = (NbBipRecus == 999);
  }  //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  //----------- RELEVAGE BOUTON --------------
  if (DelaiAlarmAppuiBoutonDemisecondes == 0) {
    DelaiAlarmAppuiBoutonDemisecondes = -1;
    RelevageBoutons();
  }
  //---- Gestion au démarrage ESP----------
  if (PhaseProcessAlarm == 0) { TransitionPhaseProcessAlarm(100, -1, strPhaseProcessAlarm(100), true); }
  //----------fin d'un délai pour les phases concernées----------------------------------------
  if (DelaiProcessAlarmSecondes == 0) {
    DelaiProcessAlarmSecondes = -1;
    //Serial.print(" / PhaseProcessAlarm = ");
    //Serial.println(PhaseProcessAlarm);
    if (PhaseProcessAlarm == 200) {
      PushClientWifiTextArea("fin délai ack sans bip", false);
      TransitionPhaseProcessAlarm(210, -1, strPhaseProcessAlarm(210), false);
    } else if (PhaseProcessAlarm == 300) {
      PushClientWifiTextArea("fin délai ack sans 3 bips",false);
      TransitionPhaseProcessAlarm(310, -1, strPhaseProcessAlarm(310), false);
    } else if (PhaseProcessAlarm == 320) {
      PushClientWifiTextArea("fin délai de sortie sans bip", false);
      TransitionPhaseProcessAlarm(330, -1, strPhaseProcessAlarm(330), false);
    }
  }
  //----------------------------------------------------------------------------
  if (NumBoutonAlarm == 1) {  //ON
    PushClientWifiTextArea("Commande ALARME ON", true);
    NumBoutonAlarm = 0;
    TransitionPhaseProcessAlarm(300, 7, strPhaseProcessAlarm(300), 0);
  }
  //----------------------------------------------------------------------------
  if (NumBoutonAlarm == 2) {  //OFF
    PushClientWifiTextArea("Commande ALARME OFF", true);
    NumBoutonAlarm = 0;
    if (isAlarmeDeclenchee) {
      TransitionPhaseProcessAlarm(270, -1, strPhaseProcessAlarm(270), false);
    } else {
      TransitionPhaseProcessAlarm(200, 7, strPhaseProcessAlarm(200), false);
    }
  }
  //----------------------------------------------------------------------------
  int delaidepuisON;
  if (NbBipRecus > 0) {
    delaidepuisON = CompteurSecondesJour - secondeON;
    if ((is1bip) or (isACKOFFpostdeclenchement)) {
      if (isACKOFFpostdeclenchement) {
        //Serial.println("isACKOFFpostdeclenchement");
      }
      switch (PhaseProcessAlarm) {
        case 100:
          TransitionPhaseProcessAlarm(200, -1, strPhaseProcessAlarm(200), false);
          break;
        case 200:
          TransitionPhaseProcessAlarm(220, -1, strPhaseProcessAlarm(220), false);
          break;
        case 300:
        case 310:
        case 320:  // 1 bip sur délai de sortie
          if (delaidepuisON < 23) {
            //très probablement un OFF télécommande
            PushClientWifiTextArea("1 bip sur délai de sortie..." + String(delaidepuisON) + "s", false);
            TransitionPhaseProcessAlarm(210, -1, strPhaseProcessAlarm(210), true);
          } else {
            //bip fin délai
            PushClientWifiTextArea("fin délai de sortie : bip " + String(delaidepuisON) + "s", false);
            TransitionPhaseProcessAlarm(330, -1, strPhaseProcessAlarm(330), true);
          }
          break;
        case 330:
          //le bip mystérieux des 2 minutes ?
          if ((delaidepuisON > 105) and (delaidepuisON < 135)) {
            PushClientWifiTextArea("-> le bip mystérieux des 2 minutes..." + String(delaidepuisON) + "s", false);
          } else {
            PushClientWifiTextArea("1 bip sur surveillance " + String(delaidepuisON) + "s", true);
            TransitionPhaseProcessAlarm(210, -1, strPhaseProcessAlarm(210), false);
            //Serial.print("PhaseProcessAlarm = ");
            //Serial.print(PhaseProcessAlarm);
            //Serial.println(" // 1 bip / 330 ");
            //Serial.print("delaidepuisON = ");
            //Serial.println(delaidepuisON);
          }
          break;
        default:
          PushClientWifiTextArea(" 1 bip = ???", true);
          //Serial.print(" / PhaseProcessAlarm = ");
          //Serial.print(PhaseProcessAlarm);
          //Serial.println(" //  1 bip = ??? à " + String(delaidepuisON) + "s");
      }  //end switch
    } else if (is3bips) {
      secondeON = CompteurSecondesJour;
      if (PhaseProcessAlarm == 300) {
        PushClientWifiTextArea("Commande ALARME ON confirmée", false);
        TransitionPhaseProcessAlarm(320, ConstIntDelaiSortie, strPhaseProcessAlarm(320), false);
      } else {
        if (PhaseProcessAlarm <= 320) {
          //dans tous les cas=320  3bips => bouton ON + ack de la télécommande
          TransitionPhaseProcessAlarm(320, 30, strPhaseProcessAlarm(320), false);
        } else if (PhaseProcessAlarm == 320) {
          TransitionPhaseProcessAlarm(320, 30, "ON sur ON confirmé (320)", false);
        } else {
          PushClientWifiTextArea(String(MemoCompteurIRQAlarm) + " bips > 320 = ???", false);
          //Serial.print("PhaseProcessAlarm = ");
          //Serial.print(PhaseProcessAlarm);
          //Serial.println(String(MemoCompteurIRQAlarm) + " bips > 320 = ???");
        }
      }
    } else if (isACKOFFpostdeclenchement) {
      PushClientWifiTextArea("lilililililili bips", true);
      TransitionPhaseProcessAlarm(220, 30, strPhaseProcessAlarm(220), false);
    } else {  //ni ACKON ni ACKOFF ni isACKOFFpostdeclenchement
      PushClientWifiTextArea(String(MemoCompteurIRQAlarm) + " bips = ???", true);
      //Serial.print("PhaseProcessAlarm = ");
      //Serial.print(PhaseProcessAlarm);
      //Serial.println(String(MemoCompteurIRQAlarm) + " bips = ???");
      TransitionPhaseProcessAlarm(110, 30, strPhaseProcessAlarm(110), false);
    }
  }  //if (NbBipRecus > 0 ) {
     //----------------------------------------------------------------------------
}  //end void GESTION_ALARM()





void TransitionPhaseProcessAlarm(int newphase, int delai, String message, bool withdate) {
  PushClientWifiTextArea(message, withdate);
  PhaseProcessAlarm = newphase;
  DelaiProcessAlarmSecondes = delai;
  //Serial.print("PhaseProcessAlarm = ");
  //Serial.print(PhaseProcessAlarm);
  //Serial.print(" / Delai = ");
  //Serial.println(delai);
}  //END void TransitionPhaseProcessAlarm()


void ActivationBoutonAlarm(int numbouton) {
  switch (numbouton) {
    case 1:  //bouton ON
      AppuiBoutonON();
      secondeON = CompteurSecondesJour;  //au cas où la détection des 3 bips ne fonctionnerait pas
      break;
    case 2:  //bouton OFF
      AppuiBoutonOFF();
      break;
  }
  DelaiAlarmAppuiBoutonDemisecondes = 2;
  NumBoutonAlarm = numbouton;
}  //END void ActivationBoutonAlarm

void AppuiBoutonON() {
  digitalWrite(PinAlarmOFF, HIGH);  // HIGH => bouton NON APPUYE OFF
  digitalWrite(PinAlarmON, LOW);    // LOW => bouton ENFONCE ON
}
void AppuiBoutonOFF() {
  digitalWrite(PinAlarmON, HIGH);  // HIGH => bouton NON APPUYE ON
  digitalWrite(PinAlarmOFF, LOW);  // LOW => bouton ENFONCE  OFF
}
void RelevageBoutons() {
  digitalWrite(PinAlarmON, HIGH);   // HIGH => bouton NON APPUYE ON
  digitalWrite(PinAlarmOFF, HIGH);  // HIGH => bouton NON APPUYE OFF
}

//---------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------

void AlimentationESPB(byte newetatdemande , int dureeON) { // 0 OFF permanent   1=ON avec durée  2=ON permanent
  // un ON avec durée ne peut pas remplacer ON permanent
  bool isToOFF = false;
  bool isToON = false;
  switch (newetatdemande) {
    case 0:
      isToOFF = true;
      break;
    case 1 ://ESPB ON temporisé
      //si ON tempo demandé et que ON permanent avant, on reste On permanent
      if (byteEtatAlimentationESPB != 2) {
        DureeAlimentationESPB = dureeON; 
        String str = "ESP113 ON tempo " + String(dureeON) + " secondes";
        //PushClientWifiTextArea(str, false);       
        if (byteEtatAlimentationESPB == 0) {
          isToON = true; //allumage car éteint auparavent
        }
        byteEtatAlimentationESPB = 1;
      }
      break;
    case 2 :  //ESPB ON permanent
      DureeAlimentationESPB = -1; //ON permanent
      PushClientWifiTextArea("ESP113 ON permanent", false);       
      if (byteEtatAlimentationESPB == 0) {
        isToON = true; //allumage car éteint auparavent
      }
      byteEtatAlimentationESPB = 2;
      break;
    case 3 :   //demande ESP OFF exécutée uniquement si pas déjà en ON permanent
      if (byteEtatAlimentationESPB != 2) {
        isToOFF = true;
      } else 
      break;
    default :
      break;
  } //end switch
  //-------------------------------------------
  if (isToOFF) {   // réalisation ESPB OFF 
    DureeAlimentationESPB = 0;
    PhaseAlimESPB = 0;
    IsESPBOperationnel = false;
    byteEtatAlimentationESPB = 0;
    PushClientWifiTextArea("ESP113 OFF", false);
    digitalWrite(PinEnableESPB, HIGH);             
  } 
  if (isToON) {   // réalisation ESPB ON (mais peut etre déjà en cours)
    TimeOutPhaseAlimESPB = 5; //secondes
    PhaseAlimESPB = 10;
    digitalWrite(PinEnableESPB, LOW);             
  } 
} //END AlimentationESPB(


void GESTION_ALIM_ESPB() { //PARCOURU TOUTES LES SECONDES
  //Serial.print("DureeAlimentationESPB = ");Serial.println(DureeAlimentationESPB);
  //Serial.print("PhaseAlimESPB = ");Serial.println(PhaseAlimESPB);
  //Serial.print("  byteEtatAlimentationESPB = ");Serial.println(byteEtatAlimentationESPB);
  //// vérification et décompte si ALIM temporaire ESPB
  if (DureeAlimentationESPB > 0) { // -1 si ON permanent
    DureeAlimentationESPB --;
    if (DureeAlimentationESPB == 0) {AlimentationESPB (0,0); } // OFF
  }
  /*
  if (PhaseAlimESPB > 0) {
    /// Delai pour que ESPB confirme opérationnel
    switch(PhaseAlimESPB) {
      case 10 : 
        Serial.println("PhaseAlimESPB = 10 / attente ESPB opérationnel");
        TimeOutPhaseAlimESPB = 20;
        PhaseAlimESPB = 30;
        break;
      case 30 : 
        Serial.println("PhaseAlimESPB = 30 / attente ESPB opérationnel");
        TimeOutPhaseAlimESPB --;
        if (digitalRead(PinX1_Alim113OPE) == HIGH) { PhaseAlimESPB = 40;}; 
        if(TimeOutPhaseAlimESPB == 0) { PhaseAlimESPB = 31;};
        break;
      case 31 : //TimeOut atteint
        PushClientWifiTextArea("PhaseAlimESPB = 31 / ECHEC : ESP113 NON OPERATIONNEL",false);      
        AlimentationESPB (0,0); 
        break;
      case 40 : //ESPB opérationnel
        IsESPBOperationnel = true;
        PushClientWifiTextArea("PhaseAlimESPB = 40 / ESP113 OPERATIONNEL",false);      
        PhaseAlimESPB = 100;
        break;
    }//end switch
  }// endif (PhaseAlimESPB > 0)
  */
} //END GESTION_ALIM_ESPB()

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
            str = "ACK OK commande n° " + strReferenceCommandEnCours + " en cours" ;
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
//traitement commande reçue de ESP113
}


//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************



void EnvoiSMSAlarme(byte numSMSAlarme, bool withdate) {  //0 pas de date 1 date sans CR  2 date avec CR / PushClientWifiTextArea
  //on positionne les datas sur le connecteur de sortie vers ArduinoSMS
  //Serial.print("Fonction EnvoiSMSAlarme : ");
  //Serial.println(numSMSAlarme);
  if (numOldSMSAlarme == numSMSAlarme) {
    //Serial.println("on n'envoie pas deux fois le même!!!");
  } else {
    numOldSMSAlarme = numSMSAlarme;
    EnvoiSMS(numSMSAlarme, withdate , 1); //byte num, byte bytepushclientwithdate, byte priority
  }
}

void EnvoiSMSAlerteELEC(byte numSMSAlerteELEC, bool withdate) {
  if (numOldSMSAlerteELEC == numSMSAlerteELEC) {
    //on n'envoie pas deux fois le même!!!
  } else {
    numOldSMSAlerteELEC = numSMSAlerteELEC;
    EnvoiSMS(numSMSAlerteELEC, withdate , 2); //byte num, byte bytepushclientwithdate, byte priority
  }
}

void EnvoiSMSAlerteEAU(byte numSMSAlerteEAU, bool withdate) {
  if (numOldSMSAlerteEAU == numSMSAlerteEAU) {
    //on n'envoie pas deux fois le même!!!
  } else {
    numOldSMSAlerteEAU = numSMSAlerteEAU;
    EnvoiSMS(numSMSAlerteEAU, withdate , 3); //byte num, byte bytepushclientwithdate, byte priority
  }
}

void EnvoiSMStest(byte numSMStest) {
  EnvoiSMS(numSMStest, true , 9);  //byte num, bool withdate, byte priority
}

void EnvoiSMS(byte num, bool withdate, byte priority) {
  String str;
  String strnum = String(num);
  //------------------------------------
  switch(num) {
    case 0 : 
      str = "Test pseudo SMS";
      break;
    case 1 : 
      str = "Test SMS";
      break;
    case 2 : 
      str = "ALARME DECLENCHEE";
      break;
    case 3 : 
      str = "FIN ALARME";
      break;
    case 4 : 
      str = "220V ABSENT";
      break;
    case 5 : 
      str = "220v OK";
      break;
    case 6 : 
      str = "MANQUE EAU";
      break;
    case 7 : 
      str = "EAU OK";
      break;
    default : 
      str = "?";
      break;
  }
  //------------------------------------
  if (boolAutorisationEnvoiSMS) {
    PushClientWifiTextArea("Cde Envoi SMS n° " + strnum + " " + str , withdate);
    InsererCommandeDansPileEnvoiVersESPB(num , priority , 180 , true , true );   // (byte numinfo , byte priority , int timeoutcde , bool boolwithACK , bool boolwithCR)
  } else {

    PushClientWifiTextArea("SMS bloqué n° " + strnum + " " + str, withdate);
  }
}  //end EnvoiSMS






//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************
//**********************************************************************************************************************************************