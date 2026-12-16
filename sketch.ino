/*
 * BTS CIEL option B - Gestion automatisée et supervision d'une citerne
 * Carte : ESP32 DevKit V1 (simulation Mokxi)
 *
 * Entrées : N1, N2, N3 = interrupteurs en INPUT_PULLUP, contact vers GND
 *           -> broche lue LOW  = seuil atteint (actif à l'état bas)
 * Sorties : P1, P2 (LED vertes) + relais 2 voies IN1/IN2 (GPIO19/18) -> 2 pompes,
 *           V1 (voyant rouge), BZ1 (buzzer sur GPIO5, via un transistor NPN)
 * Bouton BP (GPIO14, INPUT_PULLUP) : acquittement = coupe la sirène au niveau 3
 * LCD 16x2 I2C : SDA = GPIO21, SCL = GPIO22, adresse 0x27
 * Web : page de supervision sur "/" (panneau Web Mokxi : http://192.168.4.2/)
 *       + données JSON sur "/api/status"
 *
 * Bibliothèque à ajouter dans Mokxi : "LiquidCrystal I2C"
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------- Brochage (tableau E/S) ----------
const int PIN_N1 = 32;   // détecteur niveau 1
const int PIN_N2 = 33;   // détecteur niveau 2
const int PIN_N3 = 25;   // détecteur niveau 3 (critique)
const int PIN_P1 = 26;   // commande pompe 1
const int PIN_P2 = 27;   // commande pompe 2
const int PIN_V1 = 13;   // voyant rouge
const int PIN_BZ = 5;    // buzzer / sirène (via transistor)
const int PIN_RL1 = 19;  // relais voie 1 -> pompe 1
const int PIN_RL2 = 18;  // relais voie 2 -> pompe 2
const int PIN_BP = 14;   // bouton d'acquittement (appuyé = LOW)

const uint8_t LCD_ADRESSE = 0x27;
const int FREQ_SIRENE = 1000;   // Hz

// ---------- Wi-Fi (ne jamais publier un vrai mot de passe sur GitHub) ----------
const char* WIFI_SSID = "Wokwi-GUEST";   // réseau de test du simulateur
const char* WIFI_MDP  = "";              // à renseigner en réel

LiquidCrystal_I2C lcd(LCD_ADRESSE, 16, 2);
WebServer serveur(80);

// ---------- États du système ----------
const int NIVEAU_ERREUR = -1;

struct EtatSysteme {
  bool n1, n2, n3;      // seuils atteints (état fonctionnel, pas électrique)
  int  niveau;          // 0, 1, 2, 3 ou NIVEAU_ERREUR
  bool pompe1, pompe2;
  bool voyant, sirene;
};

EtatSysteme etat;
bool alarmeAcquittee = false;   // true = sirène coupée par le bouton
EtatSysteme etatPrecedent = { false, false, false, -99, false, false, false, false };

// ---------- Acquisition ----------
// INPUT_PULLUP : contact fermé vers GND -> LOW -> seuil atteint
bool seuilAtteint(int broche) {
  return digitalRead(broche) == LOW;
}

void lireDetecteurs() {
  etat.n1 = seuilAtteint(PIN_N1);
  etat.n2 = seuilAtteint(PIN_N2);
  etat.n3 = seuilAtteint(PIN_N3);
}

// ---------- Traitement ----------
// Seules combinaisons cohérentes : 000, 100, 110, 111
int determinerNiveau() {
  if (!etat.n1 && !etat.n2 && !etat.n3) return 0;
  if ( etat.n1 && !etat.n2 && !etat.n3) return 1;
  if ( etat.n1 &&  etat.n2 && !etat.n3) return 2;
  if ( etat.n1 &&  etat.n2 &&  etat.n3) return 3;
  return NIVEAU_ERREUR;   // ex. N2 actif alors que N1 inactif
}

void calculerSorties() {
  switch (etat.niveau) {
    case 0: etat.pompe1 = false; etat.pompe2 = false; etat.voyant = false; etat.sirene = false; break;
    case 1: etat.pompe1 = true;  etat.pompe2 = false; etat.voyant = false; etat.sirene = false; break;
    case 2: etat.pompe1 = true;  etat.pompe2 = true;  etat.voyant = false; etat.sirene = false; break;
    case 3: etat.pompe1 = true;  etat.pompe2 = true;  etat.voyant = true;  etat.sirene = !alarmeAcquittee;  break;
    default:
      // ÉTAT SÛR choisi : les deux pompes en marche.
      // Justification : un détecteur supérieur est actif, donc l'eau est peut-être
      // haute ; le risque principal de l'installation est le débordement.
      // Le voyant clignote pour signaler l'anomalie (géré dans appliquerSorties).
      etat.pompe1 = true; etat.pompe2 = true; etat.voyant = true; etat.sirene = false;
      break;
  }
}

// ---------- Commande des sorties ----------
void appliquerSorties() {
  digitalWrite(PIN_P1, etat.pompe1 ? HIGH : LOW);
  digitalWrite(PIN_P2, etat.pompe2 ? HIGH : LOW);
  // module relais "trigger low" (réglage par défaut dans Mokxi) : LOW = pompe en marche
  digitalWrite(PIN_RL1, etat.pompe1 ? LOW : HIGH);
  digitalWrite(PIN_RL2, etat.pompe2 ? LOW : HIGH);

  if (etat.niveau == NIVEAU_ERREUR) {
    // clignotement 2 Hz du voyant en cas d'anomalie
    digitalWrite(PIN_V1, (millis() / 250) % 2 ? HIGH : LOW);
  } else {
    digitalWrite(PIN_V1, etat.voyant ? HIGH : LOW);
  }

  // tone()/noTone() appelés seulement lors d'un changement d'état
  if (etat.sirene != etatPrecedent.sirene) {
    if (etat.sirene) tone(PIN_BZ, FREQ_SIRENE);
    else             noTone(PIN_BZ);
  }
}

// ---------- Affichage LCD ----------
const char* texteOnOff(bool b) { return b ? "ON " : "OFF"; }

void afficherLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (etat.niveau == NIVEAU_ERREUR) {
    lcd.print("ERREUR NIVEAU");
    lcd.setCursor(0, 1);
    lcd.print("Capteurs ");
    lcd.print(etat.n1); lcd.print(etat.n2); lcd.print(etat.n3);
    return;
  }
  if (etat.niveau == 3) {
    lcd.print("!ALERTE CRITIQUE");
  } else {
    lcd.print("CITERNE:NIVEAU ");
    lcd.print(etat.niveau);
  }
  lcd.setCursor(0, 1);
  lcd.print("P1:"); lcd.print(texteOnOff(etat.pompe1));
  lcd.print(" P2:"); lcd.print(texteOnOff(etat.pompe2));
}

// ---------- Page Web (consultative, aucune commande) ----------
// Mokxi bloque le JavaScript dans son panneau Web : la page est donc
// construite par l'ESP32 et se recharge toute seule chaque seconde
// grâce à <meta http-equiv="refresh" content="1">.
String texteMarche(bool b) {
  return b ? "<b style='color:#090'>MARCHE</b>" : "<span style='color:#888'>ARRET</span>";
}

void routeRacine() {
  String nomNiveau;
  if (etat.niveau == NIVEAU_ERREUR) nomNiveau = "ERREUR";
  else if (etat.niveau == 3)        nomNiveau = "CRITIQUE";
  else                              nomNiveau = String(etat.niveau);

  String html = "<!DOCTYPE html><html lang='fr'><head><meta charset='utf-8'>";
  html += "<meta http-equiv='refresh' content='1'>";
  html += "<title>Supervision citerne</title>";
  html += "<style>body{font-family:sans-serif;max-width:420px;margin:20px auto}"
          "td{padding:6px 12px;border-bottom:1px solid #ddd}"
          ".alerte{background:#c00;color:#fff;padding:10px;text-align:center}</style>";
  html += "</head><body><h2>Supervision citerne</h2>";
  if (etat.niveau == 3)             html += "<p class='alerte'>ALERTE : NIVEAU CRITIQUE</p>";
  if (etat.niveau == NIVEAU_ERREUR) html += "<p class='alerte'>ANOMALIE DETECTEURS</p>";
  html += "<table>";
  html += "<tr><td>Niveau</td><td><b>" + nomNiveau + "</b></td></tr>";
  html += "<tr><td>Pompe 1</td><td>" + texteMarche(etat.pompe1) + "</td></tr>";
  html += "<tr><td>Pompe 2</td><td>" + texteMarche(etat.pompe2) + "</td></tr>";
  html += "<tr><td>Voyant rouge</td><td>" + texteMarche(etat.voyant) + "</td></tr>";
  html += "<tr><td>Sirene</td><td>" + texteMarche(etat.sirene) + "</td></tr>";
  html += "</table><p><small>Page consultative, actualisee chaque seconde.</small></p>";
  html += "</body></html>";
  serveur.send(200, "text/html", html);
}

void routeStatus() {
  String json = "{";
  json += "\"n1\":" + String(etat.n1 ? "true" : "false") + ",";
  json += "\"n2\":" + String(etat.n2 ? "true" : "false") + ",";
  json += "\"n3\":" + String(etat.n3 ? "true" : "false") + ",";
  json += "\"niveau\":" + String(etat.niveau) + ",";
  json += "\"pompe1\":" + String(etat.pompe1 ? "true" : "false") + ",";
  json += "\"pompe2\":" + String(etat.pompe2 ? "true" : "false") + ",";
  json += "\"voyant\":" + String(etat.voyant ? "true" : "false") + ",";
  json += "\"sirene\":" + String(etat.sirene ? "true" : "false");
  json += "}";
  serveur.send(200, "application/json", json);
}

void demarrerWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_MDP);
  Serial.print("Connexion Wi-Fi");
  unsigned long debut = millis();
  // délai max 10 s : l'automatisme doit fonctionner même sans réseau
  while (WiFi.status() != WL_CONNECTED && millis() - debut < 10000) {
    delay(250);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nConnecte, IP : ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWi-Fi indisponible, fonctionnement local uniquement");
  }
  serveur.on("/", routeRacine);
  serveur.on("/api/status", routeStatus);
  serveur.begin();
}

// ---------- Programme principal ----------
void setup() {
  Serial.begin(115200);

  pinMode(PIN_N1, INPUT_PULLUP);
  pinMode(PIN_N2, INPUT_PULLUP);
  pinMode(PIN_N3, INPUT_PULLUP);
  pinMode(PIN_P1, OUTPUT);
  pinMode(PIN_P2, OUTPUT);
  pinMode(PIN_V1, OUTPUT);
  pinMode(PIN_BZ, OUTPUT);
  pinMode(PIN_RL1, OUTPUT);
  pinMode(PIN_RL2, OUTPUT);
  pinMode(PIN_BP, INPUT_PULLUP);

  // au démarrage, toutes les sorties à l'arrêt
  digitalWrite(PIN_P1, LOW);
  digitalWrite(PIN_P2, LOW);
  digitalWrite(PIN_RL1, HIGH);   // HIGH = relais au repos = pompe arrêtée
  digitalWrite(PIN_RL2, HIGH);
  digitalWrite(PIN_V1, LOW);
  noTone(PIN_BZ);

  Wire.begin(21, 22);   // SDA, SCL
  lcd.init();
  lcd.backlight();
  lcd.print("Citerne ESP32");
  lcd.setCursor(0, 1);
  lcd.print("Demarrage...");

  demarrerWiFi();
}

void loop() {
  lireDetecteurs();
  etat.niveau = determinerNiveau();

  // Bouton d'acquittement : coupe la sirène tant que le niveau reste critique
  if (etat.niveau == 3 && digitalRead(PIN_BP) == LOW) alarmeAcquittee = true;
  if (etat.niveau != 3) alarmeAcquittee = false;   // réarmement automatique

  calculerSorties();
  appliquerSorties();

  // LCD et moniteur série mis à jour seulement si quelque chose change
  bool change = etat.niveau != etatPrecedent.niveau ||
                etat.n1 != etatPrecedent.n1 || etat.n2 != etatPrecedent.n2 ||
                etat.n3 != etatPrecedent.n3;
  if (change) {
    afficherLCD();
    Serial.printf("N1=%d N2=%d N3=%d -> niveau %d | P1=%d P2=%d V1=%d BZ=%d\n",
                  etat.n1, etat.n2, etat.n3, etat.niveau,
                  etat.pompe1, etat.pompe2, etat.voyant, etat.sirene);
  }
  etatPrecedent = etat;

  serveur.handleClient();   // répond à la page Web
  delay(20);
}
