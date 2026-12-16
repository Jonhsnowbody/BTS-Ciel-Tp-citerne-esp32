<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:00c6ff,100:0072ff&height=200&section=header&text=Citerne%20Intelligente%20ESP32&fontSize=40&fontColor=ffffff&animation=fadeIn" width="100%" />

<img src="logo_lycee.png" alt="Logo du Lycée Mémona Hintermann Affejee" width="160" />

### 🏫 Lycée Mémona Hintermann Affejee · BTS CIEL option B « Électronique et Réseaux »

**Gestion automatisée et supervision d'une citerne**
<br>
<sub>Simulation sous Mokxi · ESP32 · Affichage LCD I²C · Supervision Web · Publication GitHub</sub>

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=22&pause=1000&color=0072FF&center=true&vCenter=true&width=600&lines=%F0%9F%92%A7+Je+surveille+le+niveau+d'eau;%F0%9F%94%84+Je+d%C3%A9marre+les+pompes;%F0%9F%9A%A8+Je+donne+l'alerte+!;%F0%9F%8C%90+Je+publie+une+page+Web" />

![ESP32](https://img.shields.io/badge/ESP32-DevKit_V1-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-C++-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Mokxi](https://img.shields.io/badge/Simul%C3%A9_sur-Mokxi-6C3FC5?style=for-the-badge)
![BTS CIEL](https://img.shields.io/badge/BTS-CIEL_option_B-1E90FF?style=for-the-badge)
![Wi-Fi](https://img.shields.io/badge/Wi--Fi-Page_Web-FF9800?style=for-the-badge&logo=wifi&logoColor=white)
![I2C](https://img.shields.io/badge/LCD-I2C_0x27-555555?style=for-the-badge)

<br>

[![Essayer la simulation](https://img.shields.io/badge/ESSAYER_LA_SIMULATION-00C853?style=for-the-badge)](https://mokxi.com/p/oOlb740hdWAZXGH8)
[![Voir l'organigramme](https://img.shields.io/badge/VOIR_L'ORGANIGRAMME-0072FF?style=for-the-badge)](#organigramme)
[![Laisser une étoile](https://img.shields.io/badge/LAISSER_UNE_%C3%89TOILE-FFC107?style=for-the-badge&logo=github&logoColor=black)](https://github.com/Jonhsnowbody/BTS-Ciel-Tp-citerne-esp32)

</div>

---

<a id="pourquoi"></a>

## 🔥 Pourquoi ce projet est cool

> **Une vraie citerne, un vrai problème, une vraie solution… et zéro matériel pour l'essayer !**

| 🤖 | 🛡️ | 🌐 | 🎮 |
|:---:|:---:|:---:|:---:|
| **100 % automatique** | **Anti-débordement** | **Suivi à distance** | **Testable en 1 minute** |
| Les pompes démarrent toutes seules | Même si un capteur tombe en panne | Page Web + API JSON | Directement dans le navigateur |

---

<a id="resume"></a>

## ⏱️ Le projet en 30 secondes

> **Pas besoin de connaître l'électronique pour comprendre !** 😉

1. 🪣 Une **citerne** se remplit d'eau.
2. 📏 Trois **capteurs** disent jusqu'où l'eau est montée : un peu, beaucoup, ou trop.
3. 🧠 Une petite **carte électronique** (l'ESP32) lit les capteurs.
4. 🔄 Plus l'eau monte, plus elle allume de **pompes** pour vider la citerne.
5. 🚨 Si l'eau arrive tout en haut : **lumière rouge + sirène** !
6. 📟 Un **petit écran** et une **page Web** montrent ce qui se passe.

👉 Tout est **simulé sur ordinateur** : on clique sur les capteurs et on voit le système réagir.

> 📖 Un mot te bloque ? Regarde le [**petit lexique**](#lexique) en bas de la page.

---

<a id="sommaire"></a>

## 📑 Sommaire

| | | |
|:---:|:---:|:---:|
| [🎯 Contexte](#contexte) | [📋 Cahier des charges](#cahier-des-charges) | [🏗️ Architecture](#architecture) |
| [🖼️ Aperçu](#apercu) | [🧰 Matériel](#materiel) | [🔌 Brochage](#brochage) |
| [🧭 Organigramme](#organigramme) | [⚙️ Fonctionnement](#fonctionnement) | [📟 Écran LCD](#ecran-lcd) |
| [🌐 Page Web](#page-web) | [🚀 Lancer dans Mokxi](#lancer) | [🧪 Essais](#essais) |
| [⚡ Montage réel](#montage-reel) | [🛠️ Problèmes rencontrés](#problemes) | [🎓 Compétences](#competences) |
| [⏱️ En 30 secondes](#resume) | [📖 Lexique](#lexique) | [👤 Auteur](#auteur) |

---

<a id="contexte"></a>

## 🎯 Contexte du TP

> Une installation technique possède une **citerne d'eau**. Elle se remplit toute seule (ce remplissage n'est pas étudié ici).
> Il faut **surveiller le niveau** pour vider la citerne avec des pompes et **éviter le débordement**. 💦

La citerne a **3 détecteurs de niveau**, placés à 3 hauteurs différentes :

```
   ┌──────────────┐
   │  ~~~~~~~~~~  │ ← N3 : niveau critique 🚨
   │              │
   │  ~~~~~~~~~~  │ ← N2 : niveau 2
   │              │
   │  ~~~~~~~~~~  │ ← N1 : niveau 1
   │   💧 eau 💧  │
   └──────────────┘
```

### 🚀 La mission

| | Étape |
|:---:|---|
| 🔍 | Analyser le besoin |
| ✏️ | Concevoir et simuler le système dans Mokxi |
| 💻 | Programmer l'ESP32 |
| 🧪 | Valider tous les scénarios d'essai |
| 🔧 | Réaliser ou vérifier le montage réel |

### 📐 Périmètre

- ❌ Le **remplissage** de la citerne est hors étude : le programme ne le commande pas.
- 🎚️ Dans Mokxi, les **détecteurs** sont des **interrupteurs**. En vrai, ce seraient des **flotteurs**.
- 💧 Les **pompes** sont de vraies **mini-pompes** commandées par un **module relais 2 voies**. Les LED vertes montrent quand elles tournent.
- 🔘 Un **bouton d'acquittement** coupe la sirène au niveau critique.
- 👀 La **page Web** est **consultative** : on regarde, on ne commande rien.
- 🤖 Tout est **automatique** : seuls les 3 détecteurs décident.

### 🗂️ Les activités du TP

- ✅ **Activité 1** – Analyse : tableau E/S, table de fonctionnement, organigramme
- ✅ **Activité 2** – Simulation sous Mokxi
- ✅ **Activité 3** – Programmation de l'automatisme
- ✅ **Activité 4** – Affichage LCD I²C
- ✅ **Activité 5** – Page Web de supervision
- ✅ **Activité 6** – Publication sur GitHub
- 🧪 **Activité 7** – Validation et essais


---

<a id="cahier-des-charges"></a>

## 📋 Cahier des charges

| État | Détecteurs actifs | Pompe 1 | Pompe 2 | Voyant rouge | Sirène |
|---|:---:|:---:|:---:|:---:|:---:|
| 💧 Niveau 0 – bas | Aucun | Arrêt | Arrêt | Éteint | Arrêt |
| 💧 Niveau 1 | N1 | **Marche** | Arrêt | Éteint | Arrêt |
| 💧 Niveau 2 | N1 + N2 | **Marche** | **Marche** | Éteint | Arrêt |
| 🚨 Niveau 3 – critique | N1 + N2 + N3 | **Marche** | **Marche** | **Allumé** | **Activée** |

> [!NOTE]
> Quand l'eau **descend**, tout revient tout seul :
> - la pompe 2 s'arrête quand N2 n'est plus atteint ;
> - la pompe 1 s'arrête quand N1 n'est plus atteint ;
> - l'alarme s'arrête dès que N3 n'est plus atteint.

---

<a id="architecture"></a>

## 🏗️ Architecture

```mermaid
flowchart LR
    subgraph ENTREES[🎚️ Entrées]
        N1[N1]
        N2[N2]
        N3[N3]
    end
    subgraph CERVEAU[🧠 Traitement]
        ESP[ESP32 DevKit V1]
    end
    subgraph SORTIES[💡 Sorties]
        P1[🟢 Pompe 1]
        P2[🟢 Pompe 2]
        V1[🔴 Voyant]
        BZ[🔊 Sirène]
        LCD[📟 LCD I²C]
    end
    WEB["🌐 Page Web<br/>/ et /api/status"]
    N1 --> ESP
    N2 --> ESP
    N3 --> ESP
    ESP --> P1
    ESP --> P2
    ESP --> V1
    ESP --> BZ
    ESP --> LCD
    ESP -.->|Wi-Fi| WEB
```

| Élément | Fonction |
|---|---|
| 🎚️ 3 interrupteurs N1, N2, N3 | Lire les seuils sur 3 entrées numériques |
| 🧠 ESP32 DevKit | Lire les entrées, décider, commander les sorties |
| 🟢 2 LED + 🔁 relais 2 voies | Montrer et piloter les 2 pompes |
| 🔴 Voyant rouge + 🔊 buzzer (via transistor) | Signaler le niveau critique |
| 🔘 Bouton d'acquittement | Couper la sirène |
| 📟 LCD 16×2 I²C | Afficher le niveau et les états sur place |
| 🌐 Wi-Fi + serveur HTTP | Page Web de supervision hébergée par l'ESP32 |

---

<a id="apercu"></a>

## 🖼️ Aperçu

<div align="center">

<img src="capture_mokxi.png" alt="Montage de la citerne dans Mokxi" width="85%" />

<sub>📸 Le montage complet dans le simulateur Mokxi</sub>

</div>

---

<a id="materiel"></a>

## 🧰 Matériel

| Composant | Qté | Rôle |
|---|:---:|---|
| 🧠 ESP32 DevKit V1 | 1 | Le cerveau du système |
| 🎚️ Interrupteur à glissière | 3 | Détecteurs de niveau N1, N2, N3 |
| 🟢 LED verte + résistance 220 Ω | 2 | Pompes P1 et P2 |
| 🔴 LED rouge + résistance 220 Ω | 1 | Voyant d'alarme V1 |
| 🔊 Buzzer | 1 | Sirène BZ1 |
| 🔌 Transistor NPN 2N2222 + résistance 1 kΩ | 1 | Commander le buzzer sans fatiguer l'ESP32 |
| 🔁 Module relais 2 voies | 1 | Allumer / éteindre les pompes |
| 💧 Mini-pompe à eau | 2 | Pompes 1 et 2 |
| 🔘 Bouton poussoir | 1 | Acquittement de l'alarme |
| 📟 Écran LCD 1602 I²C | 1 | Affichage du niveau |
| 🧱 Breadboard | 1 | Une seule plaque pour tout le montage |

---

<a id="brochage"></a>

## 🔌 Brochage (tableau E/S)

| Repère | Désignation | Type | Broche ESP32 | État actif |
|:---:|---|---|:---:|:---:|
| 🟦 N1 | Détecteur niveau 1 | Entrée numérique | `GPIO 32` | **LOW** |
| 🟦 N2 | Détecteur niveau 2 | Entrée numérique | `GPIO 33` | **LOW** |
| 🟦 N3 | Détecteur niveau 3 | Entrée numérique | `GPIO 25` | **LOW** |
| 🟢 P1 | Commande pompe 1 | Sortie numérique | `GPIO 26` | HIGH |
| 🟢 P2 | Commande pompe 2 | Sortie numérique | `GPIO 27` | HIGH |
| 🔴 V1 | Voyant rouge | Sortie numérique | `GPIO 13` | HIGH |
| 🔁 RL1 | Relais voie 1 → pompe 1 | Sortie numérique | `GPIO 19` | **LOW** |
| 🔁 RL2 | Relais voie 2 → pompe 2 | Sortie numérique | `GPIO 18` | **LOW** |
| 🔊 BZ1 | Buzzer / sirène (via transistor) | Sortie numérique | `GPIO 5` | Son 1000 Hz |
| 🔘 BP | Bouton d'acquittement | Entrée numérique | `GPIO 14` | **LOW** |
| 📟 LCD | Afficheur I²C | Bus I²C | SDA `GPIO 21` · SCL `GPIO 22` | Adresse `0x27` |
| ⚡ LCD | Alimentation | Alim | `VIN (5 V)` | — |

> [!NOTE]
> **Pourquoi des entrées logiques ?** Un détecteur n'a que 2 états : l'eau est là, ou elle n'est pas là. Donc 1 ou 0.
>
> **Actif à l'état LOW** : on utilise `INPUT_PULLUP`. Quand l'interrupteur est fermé, il relie la broche au GND.
> L'ESP32 lit `LOW`, ce qui veut dire « l'eau a atteint ce niveau ».
> Le code sépare bien l'**état électrique** (HIGH/LOW) et l'**état fonctionnel** (seuil atteint ou non).

---

<a id="organigramme"></a>

## 🧭 Organigramme

Voici ce que fait le programme, en boucle, sans s'arrêter :

```mermaid
flowchart TD
    START([🔌 Démarrage]) --> INIT[⚙️ Configurer les broches<br/>Tout éteindre<br/>Démarrer LCD et Wi-Fi]
    INIT --> LIRE[🎚️ Lire N1, N2, N3]
    LIRE --> T0{N1, N2, N3<br/>tous inactifs ?}
    T0 -- Oui --> N0[💧 Niveau 0<br/>Pompes OFF]
    T0 -- Non --> T1{Seulement<br/>N1 actif ?}
    T1 -- Oui --> N1[💧 Niveau 1<br/>Pompe 1 ON]
    T1 -- Non --> T2{N1 et N2<br/>actifs ?<br/>N3 inactif}
    T2 -- Oui --> N2[💧 Niveau 2<br/>Pompes 1 et 2 ON]
    T2 -- Non --> T3{N1, N2, N3<br/>tous actifs ?}
    T3 -- Oui --> N3[🚨 Niveau 3<br/>Pompes ON<br/>Voyant ON + Sirène ON]
    T3 -- Non --> ERR[⚠️ ERREUR capteurs<br/>Pompes ON<br/>Voyant clignote]
    N0 --> AFF
    N1 --> AFF
    N2 --> AFF
    N3 --> AFF
    ERR --> AFF
    AFF{Quelque chose<br/>a changé ?}
    AFF -- Oui --> LCD[📟 Mettre à jour<br/>l'écran LCD]
    AFF -- Non --> WEB
    LCD --> WEB[🌐 Répondre à la page Web]
    WEB --> LIRE

    classDef ok fill:#d4f8d4,stroke:#2ea44f,color:#000
    classDef alerte fill:#ffd6d6,stroke:#d00,color:#000
    classDef erreur fill:#fff3c4,stroke:#e6a700,color:#000
    class N0,N1,N2 ok
    class N3 alerte
    class ERR erreur
```

---

<a id="fonctionnement"></a>

## ⚙️ Fonctionnement

| Niveau | N1 | N2 | N3 | Pompe 1 | Pompe 2 | Voyant | Sirène | Écran LCD |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|---|
| **0** | ⚪ | ⚪ | ⚪ | ⛔ | ⛔ | ⛔ | 🔇 | `CITERNE:NIVEAU 0` |
| **1** | 🔵 | ⚪ | ⚪ | ✅ | ⛔ | ⛔ | 🔇 | `CITERNE:NIVEAU 1` |
| **2** | 🔵 | 🔵 | ⚪ | ✅ | ✅ | ⛔ | 🔇 | `CITERNE:NIVEAU 2` |
| **3** 🚨 | 🔵 | 🔵 | 🔵 | ✅ | ✅ | 🔴 | 🔊 | `!ALERTE CRITIQUE` |
| **Erreur** ⚠️ | ❓ | ❓ | ❓ | ✅ | ✅ | 🔴 clignote | 🔇 | `ERREUR NIVEAU` |

<sub>🔵 actif · ⚪ inactif · ❓ combinaison impossible · ✅ marche · ⛔ arrêt</sub>

Seules 4 combinaisons sont normales : `000`, `100`, `110`, `111` (1 = seuil atteint).

<details>
<summary><b>⚠️ Et si les détecteurs se contredisent ? (clique pour voir)</b></summary>

<br>

Exemple : N2 est actif mais N1 ne l'est pas (`010`). C'est impossible en vrai : un capteur est en panne.

👉 Le programme choisit un **état sûr** :
- les **deux pompes tournent**, car l'eau est peut-être haute et le gros risque, c'est le débordement ;
- le **voyant rouge clignote** (2 fois par seconde) pour prévenir ;
- l'écran affiche `ERREUR NIVEAU` et l'état des capteurs.

</details>

<details>
<summary><b>💻 Comment le code est organisé (clique pour voir)</b></summary>

<br>

| Fonction | Rôle |
|---|---|
| `lireDetecteurs()` | Lit N1, N2, N3 |
| `determinerNiveau()` | Trouve le niveau (0 à 3) ou l'erreur |
| `calculerSorties()` | Décide l'état des pompes, du voyant, de la sirène |
| `appliquerSorties()` | Allume ou éteint vraiment les sorties |
| `afficherLCD()` | Écrit sur l'écran |
| `routeRacine()` | Envoie la page Web `/` |
| `routeStatus()` | Envoie les données JSON `/api/status` |

Les broches sont des **constantes** (`PIN_N1`, `PIN_P1`…) : on les change à un seul endroit.

</details>

---

<a id="ecran-lcd"></a>

## 📟 Écran LCD I²C

| Situation | Ligne 1 | Ligne 2 |
|---|---|---|
| Niveau normal | `CITERNE:NIVEAU 2` | `P1:ON  P2:ON` |
| Niveau critique | `!ALERTE CRITIQUE` | `P1:ON  P2:ON` |
| Erreur capteurs | `ERREUR NIVEAU` | `Capteurs 010` |

> [!TIP]
> **I²C**, c'est un bus avec seulement 2 fils de données :
> - **SDA** (GPIO 21) transporte les **données** ;
> - **SCL** (GPIO 22) donne le **rythme** (l'horloge).
>
> L'écran a une adresse : `0x27`. C'est comme son numéro de maison sur le bus.

---

<a id="page-web"></a>

## 🌐 Page Web de supervision

L'ESP32 se connecte au Wi-Fi et crée un petit site Web. 📡

| Adresse | Ce qu'on obtient |
|---|---|
| `/` | Niveau, pompes, voyant, sirène, et un message d'alerte au niveau critique. La page se recharge **toute seule chaque seconde**. |
| `/api/status` | Les données brutes en **JSON** (pour un autre programme). |

<details>
<summary><b>📦 Exemple de réponse de <code>/api/status</code></b></summary>

```json
{
  "n1": true,
  "n2": true,
  "n3": false,
  "niveau": 2,
  "pompe1": true,
  "pompe2": true,
  "voyant": false,
  "sirene": false
}
```

</details>

> [!IMPORTANT]
> 🔒 La page est **consultative** : on regarde, mais on ne peut rien commander.
> 🛜 Sans Wi-Fi, l'automatisme continue de marcher normalement.
> 🧩 Le panneau Web de Mokxi bloque le JavaScript. La page est donc fabriquée par l'ESP32 et se recharge avec une balise HTML `meta refresh`.

---

<a id="lancer"></a>

## 🚀 Lancer le projet dans Mokxi

🔗 **Ma simulation Mokxi :** [https://mokxi.com/p/oOlb740hdWAZXGH8](https://mokxi.com/p/oOlb740hdWAZXGH8)

| Étape | Action |
|:---:|---|
| 1️⃣ | Ouvre [ma simulation Mokxi](https://mokxi.com/p/oOlb740hdWAZXGH8), ou crée ton propre projet **ESP32** sur [Mokxi](https://app.mokxi.com) |
| 2️⃣ | Dans l'onglet `sketch.ino`, colle le contenu de [`sketch.ino`](sketch.ino) |
| 3️⃣ | Dans l'onglet `diagram.json`, colle le contenu de [`diagram.json`](diagram.json) |
| 4️⃣ | Ajoute la bibliothèque **`LiquidCrystal I2C`** |
| 5️⃣ | Clique sur ▶️ pour lancer la simulation |
| 6️⃣ | Bouge N1, N2, N3 et regarde les LED, les pompes, l'écran et la sirène réagir. Au niveau 3, appuie sur le bouton pour couper la sirène |
| 7️⃣ | Ouvre le panneau Web : `http://192.168.4.2/` |

---

<a id="essais"></a>

## 🧪 Essais et validation

Pour chaque essai : je bouge les interrupteurs, puis je regarde les LED, l'écran LCD et la page Web.

| Essai | N1 | N2 | N3 | Sorties attendues | Écran LCD attendu |
|---|:---:|:---:|:---:|---|---|
| Niveau 0 | 0 | 0 | 0 | Tout OFF | `CITERNE:NIVEAU 0` |
| Niveau 1 | 1 | 0 | 0 | P1 ON, P2 OFF, alarme OFF | `CITERNE:NIVEAU 1` |
| Niveau 2 | 1 | 1 | 0 | P1 ON, P2 ON, alarme OFF | `CITERNE:NIVEAU 2` |
| Niveau critique | 1 | 1 | 1 | P1 ON, P2 ON, voyant ON, sirène ON | `!ALERTE CRITIQUE` |
| Retour 3 → 2 | 1 | 1 | 0 | Alarme OFF, 2 pompes ON | `CITERNE:NIVEAU 2` |
| Retour au niveau 1 | 1 | 0 | 0 | P1 ON, P2 OFF | `CITERNE:NIVEAU 1` |
| Retour au niveau 0 | 0 | 0 | 0 | Tout OFF | `CITERNE:NIVEAU 0` |
| État incohérent | 0 | 1 | 0 | 2 pompes ON, voyant clignote, sirène OFF | `ERREUR NIVEAU` |
| Acquittement | 1 | 1 | 1 | Appui sur le bouton : sirène OFF, pompes et voyant restent ON | `!ALERTE CRITIQUE` |


---

<a id="montage-reel"></a>

## ⚡ Passer au montage réel

> [!CAUTION]
> Un ESP32 sort seulement **3,3 V** et très peu de courant. Il ne peut **pas** alimenter une vraie pompe.

- 🚫 Ne jamais brancher un moteur, un relais ou une sirène puissante **directement** sur une broche GPIO.
- 🔌 Utiliser une **interface de puissance** : module relais, transistor/MOSFET ou driver moteur.
- 🛡️ Ajouter une **diode de roue libre** sur un moteur commandé par transistor.
- 🔋 Utiliser une alimentation adaptée et relier les masses (GND).
- 🔍 Vérifier que les modules acceptent la logique **3,3 V**.
- ⚠️ En TP : seulement des **petits moteurs basse tension**. Jamais de pompe sur le secteur.

---

<a id="problemes"></a>

## 🛠️ Problèmes rencontrés

| ❌ Problème | 🔍 Cause | ✅ Solution |
|---|---|---|
| L'écran LCD s'allumait mais n'affichait aucun texte | Il était branché sur **3V3** | Brancher VCC sur **VIN (5 V)** |
| L'écran LCD n'apparaissait pas dans Mokxi | Mauvais type de composant (`wokwi-lcd1602-i2c` n'existe pas) | Utiliser `wokwi-lcd1602` avec le réglage `"pins": "i2c"` |
| Erreur de compilation à la ligne 1 | Le contenu de `diagram.json` était collé dans `sketch.ino` | Remettre chaque fichier dans **son** onglet |
| Sur GitHub, des fichiers s'appelaient `diagram (1).json` | Fichier téléchargé plusieurs fois | Renommer en `diagram.json` avant de l'envoyer |
| Les fils se croisaient et passaient sur les composants | Fils placés à la main | Touche **T** dans Mokxi pour ranger les fils |


### 🚧 Limites du prototype

- Les détecteurs sont des interrupteurs, pas de vrais flotteurs.
- Les pompes et le relais sont simulés : en vrai, il faudrait une alimentation à part pour les pompes.
- La page Web marche dans le panneau de Mokxi, pas depuis un autre appareil.

---

<a id="competences"></a>

## 🎓 Compétences BTS CIEL

| Code | Compétence | Dans ce projet |
|:---:|---|---|
| **C02** | Organiser une intervention | Préparer le poste et les essais |
| **C04** | Analyser une structure matérielle et logicielle | Entrées, sorties, fonctionnement |
| **C05** | Concevoir une structure matérielle et logicielle | Câblage, organigramme, interface |
| **C06** | Valider une structure matérielle et logicielle | Essais et cas incohérents |
| **C07** | Réaliser des maquettes et prototypes | Simulation puis montage |
| **C09** | Installer un système électronique ou informatique | Mise en service ESP32 + modules |
| **C10** | Exploiter un réseau informatique | Wi-Fi et page Web |

---

<a id="lexique"></a>

## 📖 Petit lexique

| Mot | Ça veut dire… | Exemple dans le projet |
|---|---|---|
| **ESP32** | Une petite carte électronique programmable, avec le Wi-Fi intégré | Le « cerveau » qui décide de tout |
| **Mokxi** | Un simulateur en ligne : on teste un montage sans vrai matériel | On clique sur les interrupteurs dans le navigateur |
| **Breadboard** | Une plaque à trous pour brancher les composants sans soudure | Les LED et interrupteurs y sont plantés |
| **GPIO** | Une broche de l'ESP32 qu'on peut lire ou commander | `GPIO 26` allume la pompe 1 |
| **Entrée / Sortie** | Entrée = l'ESP32 *écoute*. Sortie = l'ESP32 *agit* | Capteur = entrée, pompe = sortie |
| **HIGH / LOW** | Le courant est là (HIGH, 1) ou pas là (LOW, 0) | LED allumée = HIGH |
| **INPUT_PULLUP** | La broche est à HIGH par défaut. Elle passe à LOW quand on ferme l'interrupteur | Interrupteur fermé = l'eau est là |
| **LED** | Une petite lumière | LED verte = pompe en marche |
| **Résistance** | Un composant qui limite le courant pour protéger la LED | 220 Ω devant chaque LED |
| **Buzzer** | Un petit haut-parleur qui fait « biiip » | La sirène d'alarme |
| **LCD 16×2** | Un petit écran de 2 lignes de 16 caractères | `CITERNE:NIVEAU 2` |
| **I²C** | Une façon de parler à l'écran avec seulement 2 fils (SDA et SCL) | Adresse de l'écran : `0x27` |
| **Serveur Web** | Un programme qui envoie une page quand on la demande | L'ESP32 envoie la page de la citerne |
| **JSON** | Un format de texte simple pour échanger des données | `"niveau": 2` |
| **API** | Une adresse que les programmes utilisent pour récupérer des données | `/api/status` |
| **Organigramme** | Un dessin qui montre les étapes d'un programme | Voir la section 🧭 |
| **Relais** | Un interrupteur commandé électriquement, pour piloter un gros appareil | Pour une vraie pompe |

---

<a id="fichiers"></a>

## 📁 Structure des fichiers

```
📦 BTS-Ciel-Tp-citerne-esp32
 ┣ 📄 README.md          ← tu es ici 👋
 ┣ 📄 sketch.ino         ← le programme de l'ESP32
 ┣ 📄 diagram.json       ← le montage pour Mokxi (une seule breadboard)
 ┣ 🖼️ capture_mokxi.png  ← capture d'écran du montage
 ┗ 🏫 logo_lycee.png     ← logo du lycée
```

---

<a id="auteur"></a>

## 👤 Auteur

<div align="center">

**Nelli** · BTS CIEL option B
<br>
🏫 Lycée Mémona Hintermann Affejee

[![GitHub](https://img.shields.io/badge/GitHub-Jonhsnowbody-181717?style=for-the-badge&logo=github)](https://github.com/Jonhsnowbody)

⭐ **Le projet t'a plu ? Laisse une étoile !** ⭐

</div>
