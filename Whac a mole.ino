#include <stdlib.h>
#include <LedControl.h>

// O O X X X X X X
// O O X X X X X X
// O O X X X X X X
// O O X X X X X X 
// X X X X X X X X
// X X X X X X X X
// X X X X X X X X
// X X X X X X X X
// X X X X X X X X 

//branchements : 
// Boutons branchés avec le + sur des pins PWM, de 2 à 9, voila les branchements pour quel bouton est branché sur quel pin (vu normalement) :
//      2   3   4   5
//      9   8   7   6
//Leurs pins - sont mis en commun avec le petit breadboard.
//la matrice led 8x8 est branchée sur les pins : 5V, GRD, 10 pour Data IN, 11 pour CS et 12 CLocK


//Affiche "appuyez sur un bouton" en boucle
//Lorsqu'on appuie (entre 2 lettres), il montre tous les affichages correspondants à chacun des boutons
//décompte 3,2,1
//fait l'affichage de 15 boutons et en rajoute un pour chaque raté (certains ratés sont dus à des erreurs mécaniques)
// formule de calcul des points : (-temps + 4800)/49     pour un temps entre 50 et 5000 entre 100 et 0 points
//affiche le score, le nombre de malus
//reprend au début



//  si on appuit sur tous les boutons en même temps, çà compte bon 
//  ajouter un flash entre les deux nombre et entre les lettres doubles          (vérifier si ça a marché)

 
byte chiffre0[8] = {B00111100, B01100110, B01101110, B01110110, B01100110, B01100110, B00111100, B00000000};
byte chiffre1[8] = {B00011000, B00111000, B00011000, B00011000, B00011000, B00011000, B01111110, B00000000};
byte chiffre2[8] = {B00111100, B01100110, B00000110, B00001100, B00110000, B01100000, B01111110, B00000000};
byte chiffre3[8] = {B00111100, B01100110, B00000110, B00011100, B00000110, B01100110, B00111100, B00000000};
byte chiffre4[8] = {B00001100, B00011100, B00111100, B01101100, B01111110, B00001100, B00011110, B00000000};
byte chiffre5[8] = {B01111110, B01100000, B01111100, B00000110, B00000110, B01100110, B00111100, B00000000};
byte chiffre6[8] = {B00111100, B01100110, B01100000, B01111100, B01100110, B01100110, B00111100, B00000000};
byte chiffre7[8] = {B01111110, B01100110, B00000110, B00001100, B00011000, B00011000, B00011000, B00000000};
byte chiffre8[8] = {B00111100, B01100110, B01100110, B00111100, B01100110, B01100110, B00111100, B00000000};
byte chiffre9[8] = {B00111100, B01100110, B01100110, B00111110, B00000110, B01100110, B00111100, B00000000};

byte lettreA[8] = {B00011000, B00111100, B01100110, B01100110, B01111110, B01100110, B01100110, B00000000};
byte lettreB[8] = {B01111100, B01100110, B01100110, B01111100, B01100110, B01100110, B01111100, B00000000};
byte lettreC[8] = {B00111100, B01100110, B01100000, B01100000, B01100000, B01100110, B00111100, B00000000};
byte lettreD[8] = {B01111000, B01101100, B01100110, B01100110, B01100110, B01101100, B01111000, B00000000};
byte lettreE[8] = {B01111110, B01100000, B01100000, B01111100, B01100000, B01100000, B01111110, B00000000};
byte lettreF[8] = {B01111110, B01100000, B01100000, B01111100, B01100000, B01100000, B01100000, B00000000};
byte lettreG[8] = {B00111100, B01100110, B01100000, B01101110, B01100110, B01100110, B00111100, B00000000};
byte lettreH[8] = {B01100110, B01100110, B01100110, B01111110, B01100110, B01100110, B01100110, B00000000};
byte lettreI[8] = {B00111100, B00011000, B00011000, B00011000, B00011000, B00011000, B00111100, B00000000};
byte lettreJ[8] = {B00011110, B00000110, B00000110, B00000110, B01100110, B01100110, B00111100, B00000000};
byte lettreK[8] = {B01100110, B01101100, B01111000, B01110000, B01111000, B01101100, B01100110, B00000000};
byte lettreL[8] = {B01100000, B01100000, B01100000, B01100000, B01100000, B01100000, B01111110, B00000000};
byte lettreM[8] = {B01100011, B01110111, B01111111, B01101011, B01100011, B01100011, B01100011, B00000000};
byte lettreN[8] = {B01100011, B01110011, B01111011, B01101111, B01100111, B01100011, B01100011, B00000000};
byte lettreO[8] = {B00111100, B01100110, B01100110, B01100110, B01100110, B01100110, B00111100, B00000000};
byte lettreP[8] = {B01111100, B01100110, B01100110, B01111100, B01100000, B01100000, B01100000, B00000000};
byte lettreQ[8] = {B00111100, B01100110, B01100110, B01100110, B01101110, B00111100, B00000110, B00000000};
byte lettreR[8] = {B01111100, B01100110, B01100110, B01111100, B01111000, B01101100, B01100110, B00000000};
byte lettreS[8] = {B00111100, B01100110, B01100000, B00111100, B00000110, B01100110, B00111100, B00000000};
byte lettreT[8] = {B01111110, B01011010, B00011000, B00011000, B00011000, B00011000, B00111100, B00000000};
byte lettreU[8] = {B01100110, B01100110, B01100110, B01100110, B01100110, B01100110, B00111100, B00000000};
byte lettreV[8] = {B01100110, B01100110, B01100110, B01100110, B01100110, B00111100, B00011000, B00000000};
byte lettreW[8] = {B01100011, B01100011, B01100011, B01101011, B01111111, B01110111, B01100011, B00000000};
byte lettreX[8] = {B01100110, B01100110, B00111100, B00011000, B00111100, B01100110, B01100110, B00000000};
byte lettreY[8] = {B01100110, B01100110, B01100110, B00111100, B00011000, B00011000, B00111100, B00000000};
byte lettreZ[8] = {B01111110, B00000110, B00001100, B00011000, B00110000, B01100000, B01111110, B00000000};

byte point[8]       = {B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00011000, B00011000}; // .
byte virgule[8]     = {B00000000, B00000000, B00000000, B00000000, B00000000, B00011000, B00011000, B00110000}; // ,
byte pointExcla[8]  = {B00011000, B00011000, B00011000, B00011000, B00011000, B00000000, B00011000, B00000000}; // !
byte pointInter[8]  = {B00111100, B01100110, B00000110, B00001100, B00011000, B00000000, B00011000, B00000000}; // ?
byte deuxPoints[8]  = {B00000000, B00000000, B00011000, B00011000, B00000000, B00011000, B00011000, B00000000}; // :
byte slash[8]       = {B00000010, B00000110, B00001100, B00011000, B00110000, B01100000, B01000000, B00000000}; // /
byte antiSlash[8]   = {B01000000, B01100000, B00110000, B00011000, B00001100, B00000110, B00000010, B00000000}; //  
byte moins[8]       = {B00000000, B00000000, B00000000, B01111110, B01111110, B00000000, B00000000, B00000000}; // -
byte plus[8]        = {B00000000, B00011000, B00011000, B01111110, B01111110, B00011000, B00011000, B00000000}; // +
byte egal[8]        = {B00000000, B00000000, B01111110, B00000000, B01111110, B00000000, B00000000, B00000000}; // =
byte parOuvr[8]     = {B00001100, B00011000, B00110000, B00110000, B00110000, B00011000, B00001100, B00000000}; // (
byte parFerm[8]     = {B00110000, B00011000, B00001100, B00001100, B00001100, B00011000, B00110000, B00000000}; // )
byte arobase[8]     = {B00111100, B01000010, B10111010, B10101010, B10111010, B01000000, B00111100, B00000000}; // @
byte ast[8]         = {B00000000, B01100110, B00111100, B11111111, B00111100, B01100110, B00000000, B00000000}; // *
byte quoteSimple[8] = {B00011000, B00011000, B00010000, B00100000, B00000000, B00000000, B00000000, B00000000}; // '
byte quoteDouble[8] = {B01101100, B01101100, B01001000, B10010000, B00000000, B00000000, B00000000, B00000000}; // "
byte underscore[8]  = {B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B01111110, B01111110};
byte diese[8]       = {B00010100, B01111110, B00010100, B00010100, B01111110, B00010100, B00000000, B00000000}; 
byte dollar[8]      = {B00011000, B00111110, B01100000, B00111100, B00000110, B01111100, B00011000, B00000000}; 
byte pourcent[8]    = {B01100010, B01100100, B00001000, B00010000, B00100110, B01000110, B00000000, B00000000}; 

byte pattern2 [8] = {B11000000,B11000000,B11000000,B11000000,B00000000,B00000000,B00000000,B00000000};
byte pattern3 [8] = {B00110000,B00110000,B00110000,B00110000,B00000000,B00000000,B00000000,B00000000};
byte pattern4 [8] = {B00001100,B00001100,B00001100,B00001100,B00000000,B00000000,B00000000,B00000000};
byte pattern5 [8] = {B00000011,B00000011,B00000011,B00000011,B00000000,B00000000,B00000000,B00000000};
byte pattern6 [8] = {B00000000,B00000000,B00000000,B00000000,B00000011,B00000011,B00000011,B00000011};
byte pattern7 [8] = {B00000000,B00000000,B00000000,B00000000,B00001100,B00001100,B00001100,B00001100};
byte pattern8 [8] = {B00000000,B00000000,B00000000,B00000000,B00110000,B00110000,B00110000,B00110000};
byte pattern9 [8] = {B00000000,B00000000,B00000000,B00000000,B11000000,B11000000,B11000000,B11000000};

LedControl lc = LedControl(10, 12, 11, 1);

void setup() {
  Serial.begin(9600);
  lc.shutdown(0, false);
  randomSeed(analogRead(A0));
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  pinMode(5, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);
  pinMode(7, INPUT_PULLUP);
  pinMode(8, INPUT_PULLUP);
  pinMode(9, INPUT_PULLUP);
  lc.setIntensity(0, 1);
  for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
  
}
int tps = 0;
int randomLampe = 0;
int compteur = 0;
float resultat [30];
int lettre = 1;
bool appui = false;
bool debut = false;
int malus = 0;
bool fin = false;

// Fonction pour vérifier si un seul bouton spécifique est pressé
bool verifierBouton(int boutonCorrect) {
  // Vérifier d'abord qu'aucun autre bouton n'est pressé
  for (int i = 2; i <= 9; i++) {
    if (i != boutonCorrect && digitalRead(i) == LOW) {
      return false;  // Un autre bouton est pressé
    }
  }
  // Vérifier si le bon bouton est pressé
  return (digitalRead(boutonCorrect) == LOW);
}

void loop() {
    if (appui == false) {
        // Vérifier si un bouton est vraiment pressé (avec anti-rebond)
        if (digitalRead(2) == LOW || digitalRead(3) == LOW || digitalRead(4) == LOW || 
                digitalRead(5) == LOW || digitalRead(6) == LOW || digitalRead(7) == LOW || 
                digitalRead(8) == LOW || digitalRead(9) == LOW) {
            appui = true;
            lettre = 1;
            malus = 0;
            return;
        } else {
            if (lettre == 1){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreA[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 2){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreP[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 3){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreP[row]);}
                delay (900);
                lettre +=1;
                for (int row = 0;row<8;row++){lc.setRow(0, row, B00000000);}
                delay(50);
                return;
            }  else if (lettre == 4){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreP[row]);}
                delay (900);
                lettre +=1;
                return;
            }else if (lettre == 5){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreU[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 6){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreY[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 7){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreE[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 8){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreZ[row]);}
                delay (2000);
                lettre +=1;
                return;
            } else if (lettre == 9){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreS[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 10){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreU[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 11){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreR[row]);}
                delay (2000);
                lettre +=1;
                return;
            } else if (lettre == 12){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreU[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 13){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreN[row]);}
                delay (2000);
                lettre +=1;
                return;
            } else if (lettre == 14){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreB[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 15){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreO[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 16){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreU[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 17){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreT[row]);}
                delay (900);
                lettre +=1;
                for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                delay(50);
                return;
            }  else if (lettre == 18){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreT[row]);}
                delay (900);
                lettre +=1;
                return;
            }else if (lettre == 19){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreO[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 20){
                for (int row = 0;row<8;row++){lc.setRow(0,row,lettreN[row]);}
                delay(900);
                lettre +=1;
                return;
            } else if (lettre == 21){
                for (int row = 0;row<8;row++){lc.setRow(0,row,pointExcla[row]);}
                delay (2000);
                lettre = 1;
                return;
            }
        }
    }else{
        if (debut == false){
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern2[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern3[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern4[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern5[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern6[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern7[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern8[row]);
            }
            delay(900);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,pattern9[row]);
            }
            delay(500);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,chiffre3[row]);
            }
            delay (800);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,chiffre2[row]);
            }
            delay (700);
            for (int row = 0;row<8;row++){
                lc.setRow(0,row,chiffre1[row]);
            }
            delay (600);
            debut = true;
        }else{
            while (fin != true){
                if (compteur <= 20) {
                    int lampe = random(2, 10);  // Génère un nombre entre 2 et 9 inclus
                    tps = 0;
                    if (lampe == 2) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern2[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(2)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 3) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern3[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(3)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 4) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern4[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(4)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 5) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern5[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(5)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 6) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern6[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(6)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 7) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern7[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(7)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 8) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern8[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(8)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    } else if (lampe == 9) {
                        for (int row = 0; row < 8; row++) {
                            lc.setRow(0, row, pattern9[row]);
                        }
                        unsigned long start = millis();
                        while (digitalRead(2) == HIGH && digitalRead(3) == HIGH && digitalRead(4) == HIGH && 
                               digitalRead(5) == HIGH && digitalRead(6) == HIGH && digitalRead(7) == HIGH && 
                               digitalRead(8) == HIGH && digitalRead(9) == HIGH);
                        
                        if (verifierBouton(9)) {
                            unsigned long tps = millis() - start;
                            resultat[compteur] = tps;
                            compteur++;
                            for (int row = 0; row < 8; row++) {
                                lc.setRow(0, row, B00000000);
                            }
                            delay(random(750, 1200));
                        } else {
                            malus++;
                            delay(random(700, 900)); 
                            Serial.print("malus");
                        }
                    }
                } else if (compteur>12) {
                    for (int i = 0; i < 8;i++){
                        lc.setRow(0, i, lettreS[i]);
                    }
                    delay(900);
                    for (int i = 0; i < 8;i++){
                        lc.setRow(0, i, lettreC[i]);
                    }
                    delay(900);
                    for (int i = 0; i < 8;i++){
                        lc.setRow(0, i, lettreO[i]);
                    }
                    delay(900);
                    for (int i = 0; i < 8;i++){
                        lc.setRow(0, i, lettreR[i]);
                    }
                    delay(500);
                    for (int i = 0; i < 8; i++) {
                        lc.setRow(0, i, lettreE[i]);
                    }
                    delay(900);
                    for (int i = 0; i < 8;i++){
                        lc.setRow(0, i, deuxPoints[i]);
                    }
                    delay(700);
                    // Moyenne
                    float sum = 0;
                    for (int i = 0; i < 10; i++) sum += resultat[i];

                    sum = sum/15;
                    Serial.println(sum);
                    float points = -sum +4800;
                    Serial.println(points);
                    points = points/49;
                    Serial.println(points);
                    points = int(points);
                    Serial.println(points);

                    points = constrain(points, 0, 200);
                    points = points - malus;
                    Serial.println(points);
                    points = constrain(points, 0, 200);
                    compteur = 0;
                    int result = int(points);
                    // Affichage du score
                    String result_lettre = String(result);
                    for (int i = 0 ; i < result_lettre.length();i++){
                        char chiffre = result_lettre.charAt(i);
                        if (chiffre == '1'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre1[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '2'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre2[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '3'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre3[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '4'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre4[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '5'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre5[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '6'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre6[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '7'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre7[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '8'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre8[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '9'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre9[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }else if (chiffre == '0'){
                            for (int i = 0; i<8; i ++){
                                lc.setRow(0, i, chiffre0[i]);
                            }
                            delay(900);
                            for (int row = 0;row<8;row++){lc.setRow(0,row,B00000000);}
                            delay(50);
                        }
                    }
                    delay(2000);
                    appui = false;
                    debut = false;
                    compteur = 0;
                    break;
                }
            }
        }
    }
}