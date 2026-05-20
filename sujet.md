# Tp1: Analyse de données météorologiques canadiennes

## INF3135 - Construction et maintenance de logiciels

- **Département d'informatique, UQAM** - **Hiver 2026**  
- **Enseignant:** Serge Dogny



## 📅 Informations importantes

- **Travail individuel**
- **Date de remise:** Dimanche 22 février 2026, 23h55
- **Pénalité de retard:** Tous les commits après cette date ne seront pas considérés
- **Compilation:** Compiler sans erreurs ni avertissements sur le serveur **JAVA** de l'UQAM (**Pénalité : 50%** )
- **Remise:** Via GitLab du département (dépôt privé)
- **Pondération:** 15% de la note finale du cours

## 🎯 Contexte

Environnement et Changement climatique Canada (ECCC) collecte quotidiennement des milliers de données météorologiques provenant de stations automatisées réparties à travers le pays. Vous êtes chargé de développer un outil en ligne de commande pour analyser les données brutes de température provenant de ces stations.

Votre programme, nommé **`weatherstats`**, doit être capable de lire des fichiers de données météorologiques au format texte et de produire différents rapports statistiques selon les besoins des météorologues.


## 📚 Objectifs pédagogiques

Au terme de ce travail pratique, vous serez en mesure de:

1. **Programmer en C** : Développer un programme complet en langage C
2. **Utiliser Git** : Versionner votre code de manière professionnelle
3. **Automatiser la compilation** : Compiler votre programme à l'aide d'un Makefile
4. **Modulariser** : Décomposer un problème complexe en fonctions modulaires
5. **Manipuler les pointeurs** : Passer des arguments par adresse
6. **Gérer les flux** : Traiter des flux de données via stdin et stdout
7. **Traiter les arguments** : Gérer les arguments en ligne de commande et les codes d'erreur
8. **Automatiser** : Créer des scripts shell pour générer du code
9. **Tester** : Valider votre programme avec des tests automatisés

## 📊 Format des données

### Structure d'un fichier météorologique

Les données sont fournies dans des fichiers texte dont chaque ligne représente une mesure horaire. Voici un exemple réel de données pour l'aéroport Pierre-Elliott-Trudeau de Montréal:

```
YUL
2026-01-15
00 -18.3
01 -18.7
02 -19.2
03 -20.1
04 -19.8
05 -19.5
```

### Description du format

**Ligne 1 - Code de la station (obligatoire)**
- Code OACI de 3 ou 4 lettres majuscules
- Exemples réels: `YUL` (Montréal), `YYZ` (Toronto), `YVR` (Vancouver), `YYC` (Calgary), `YQB` (Québec), `YOW` (Ottawa), `YHZ` (Halifax)

**Ligne 2 - Date de référence (obligatoire)**
- Format: `AAAA-MM-JJ`
- Exemple: `2026-01-15`

**Lignes suivantes - Observations horaires (minimum 1)**
- Format: `HH TEMP`
- `HH`: Heure sur 2 chiffres (00 à 23)
- `TEMP`: Température en Celsius avec 1 décimale (peut être négative)
- Séparateur: un ou plusieurs espaces/tabulations

### Règles de validation

Un fichier valide doit respecter:

1. **Code de station**: Expression régulière `[A-Z]{3,4}` et doit exister dans la base de données des stations
2. **Date**: Format `AAAA-MM-JJ` avec date valide du calendrier grégorien
3. **Heure**: Entre 00 et 23 inclusivement
4. **Température**: Nombre décimal entre -60.0°C et +50.0°C
5. **Ordre chronologique**: Les heures doivent être en ordre strictement croissant
6. **Pas de doublons**: Chaque heure ne peut apparaître qu'une seule fois


## 🛠️ Le programme `weatherstats`

### Synopsis

```bash
weatherstats <command> [options]
```

### Commandes disponibles

| Commande | Description |
|----------|-------------|
| `summary` | Affiche un résumé statistique des températures |
| `report` | Génère un rapport détaillé heure par heure |
| `range` | Affiche les températures minimale et maximale |
| `info` | Affiche les métadonnées de la station |
| `list` | Liste toutes les stations météorologiques disponibles |

## 📖 Guide d'utilisation détaillé

### Commande `summary`

Calcule et affiche des statistiques agrégées pour la journée.

**Utilisation:**

```bash
# Lecture depuis un fichier (redirection)
weatherstats summary < data/yul-20260115.txt

# Lecture via pipe
cat data/yul-20260115.txt | weatherstats summary

# Avec un fichier passé en argument
weatherstats summary data/yul-20260115.txt
```

**Exemple d'entrée:** (`examples/valid/yul-simple.txt`)

```
YUL
2026-01-15
00 -18.3
03 -20.1
06 -19.5
09 -15.2
12 -12.8
15 -14.3
18 -16.7
21 -17.9
```

**Sortie attendue:**

```
========================================
WEATHER SUMMARY
========================================
Station: YUL (Montreal/Pierre Elliott Trudeau Intl)
Province: QC
Date: 2026-01-15 (Wednesday)
Observations: 8

Temperature Statistics:
  Mean:     -16.85°C
  Median:   -17.30°C
  Std Dev:   2.49°C

Period: 00:00 to 21:00 (21 hours)
========================================
```

**Détails des calculs:**

- **Moyenne (mean)**: `μ = (Σ xi) / n`
- **Médiane**: Valeur centrale si n est impair, moyenne des deux valeurs centrales si n est pair
- **Écart-type**: `σ = sqrt(Σ(xi - μ)² / (n-1))`
- Tous les résultats doivent être arrondis à 2 décimales.

### Commande `report`

Génère un rapport détaillé listant chaque observation avec des informations contextuelles.

**Utilisation:**

```bash
weatherstats report < data/yyc-20260120.txt
```

**Exemple d'entrée:** (`examples/valid/yyc-cold.txt`)

```
YYC
2026-01-20
06 -28.5
07 -27.8
08 -26.3
09 -24.7
10 -23.1
11 -21.8
```

**Sortie attendue:**

```
WEATHER REPORT - YYC (Calgary Intl)
Date: 2026-01-20 (Monday)

Time  | Temperature | Change | Status
------|-------------|--------|----------
06:00 |    -28.5°C  |   ---  | EXTREME COLD
07:00 |    -27.8°C  |  +0.7  | EXTREME COLD
08:00 |    -26.3°C  |  +1.5  | EXTREME COLD
09:00 |    -24.7°C  |  +1.6  | VERY COLD
10:00 |    -23.1°C  |  +1.6  | VERY COLD
11:00 |    -21.8°C  |  +1.3  | VERY COLD

Temperature range: -28.5°C to -21.8°C
Trend: WARMING (+6.7°C)
```

**Règles pour la colonne "Status":**

| Température | Status |
|-------------|--------|
| < -25°C | EXTREME COLD |
| -25°C à -15°C | VERY COLD |
| -15°C à -5°C | COLD |
| -5°C à +5°C | MILD |
| +5°C à +15°C | WARM |
| +15°C à +25°C | HOT |
| > +25°C | VERY HOT |

**Colonne "Change":**
- Différence avec la température précédente
- `---` pour la première observation
- Signe `+` ou `-` suivi de la valeur absolue

**Tendance (Trend):**
- `WARMING` si dernière temp > première temp (différence > 0.5°C)
- `COOLING` si dernière temp < première temp (différence > 0.5°C)
- `STABLE` si différence ≤ 0.5°C

---

### Commande `range`

Affiche rapidement les températures extrêmes de la journée.

**Utilisation:**

```bash
cat examples/valid/yvr-spring.txt | weatherstats range
```

**Exemple d'entrée:** (`examples/valid/yvr-spring.txt`)

```
YVR
2026-03-21
00 8.5
06 6.2
12 12.3
18 10.1
23 7.8
```

**Sortie attendue:**

```
Station: YVR (Vancouver Intl)
Province: BC
Date: 2026-03-21 (Saturday)

Coldest: 6.2°C at 06:00
Warmest: 12.3°C at 12:00
Daily range: 6.1°C
```

### Commande `info`

Affiche les métadonnées de la station et valide les données.

**Utilisation:**

```bash
weatherstats info < data/yqb-data.txt
```

**Exemple d'entrée:** (`examples/valid/yqb-complete.txt`)

```
YQB
2026-02-01
00 -15.2
01 -15.8
02 -16.1
03 -16.5
04 -17.2
05 -17.8
06 -18.3
07 -18.9
08 -18.5
09 -17.3
10 -16.1
11 -14.8
12 -12.3
13 -11.5
14 -11.8
15 -12.4
16 -13.2
17 -14.5
18 -15.8
19 -16.7
20 -17.4
21 -18.1
22 -18.5
23 -18.9
```

**Sortie attendue:**

```
STATION INFORMATION
===================
Code: YQB
Name: Quebec/Jean Lesage Intl
Province: QC
Date: 2026-02-01 (Sunday)

Data Quality:
  Total hours: 24
  Coverage: 100% (24/24)
  Gaps: None
  Status: COMPLETE

Temperature range: -18.9°C to -11.5°C
Data validation: PASSED
```

**Calcul de la couverture:**
- `Coverage = (nombre d'observations / 24) × 100%`

**Status:**
- `COMPLETE` si 24 observations
- `PARTIAL` si 12 à 23 observations
- `SPARSE` si moins de 12 observations

### Commande `list`

Liste toutes les stations météorologiques canadiennes disponibles.

**Utilisation:**

```bash
weatherstats list
```

**Sortie attendue:**

```
Available Canadian Weather Stations:
=====================================

AB (Alberta):
  YYC    Calgary Intl
  CYYC   Calgary Intl
  YEG    Edmonton Intl
  CYEG   Edmonton Intl

BC (British Columbia):
  YVR    Vancouver Intl
  CYVR   Vancouver Intl
  YYJ    Victoria Intl
  CYYJ   Victoria Intl

MB (Manitoba):
  YWG    Winnipeg/Richardson Intl
  CYWG   Winnipeg/Richardson Intl

NL (Newfoundland and Labrador):
  YYT    St. John's Intl
  CYYT   St. John's Intl

NS (Nova Scotia):
  YHZ    Halifax/Stanfield Intl
  CYHZ   Halifax/Stanfield Intl

ON (Ontario):
  YYZ    Toronto/Lester B. Pearson Intl
  CYYZ   Toronto/Lester B. Pearson Intl
  YOW    Ottawa/Macdonald-Cartier Intl
  CYOW   Ottawa/Macdonald-Cartier Intl

QC (Quebec):
  YUL    Montreal/Pierre Elliott Trudeau Intl
  CYUL   Montreal/Pierre Elliott Trudeau Intl
  YQB    Quebec/Jean Lesage Intl
  CYQB   Quebec/Jean Lesage Intl

SK (Saskatchewan):
  YXE    Saskatoon/John G. Diefenbaker Intl
  CYXE   Saskatoon/John G. Diefenbaker Intl

Total: 187 stations across Canada
```

## 🚨 Gestion des erreurs

### Codes de retour

| Code | Signification |
|------|---------------|
| 0 | Succès |
| 1 | Erreur d'utilisation (argument invalide) |
| 2 | Erreur de données (format invalide) |

### Messages d'erreur (affichés sur stderr)

#### Erreurs d'utilisation (code 1)

**1. Commande manquante**
```bash
$ weatherstats
ERROR: Missing command
Usage: weatherstats <command>
Available commands: summary, report, range, info, list

Try 'weatherstats list' to see available stations.
```

**2. Commande inconnue**
```bash
$ weatherstats analyze
ERROR: Unknown command 'analyze'
Available commands: summary, report, range, info, list
```

#### Erreurs de données (code 2)

**3. Code de station invalide - Format incorrect**

Fichier `examples/invalid/invalid-station-format.txt`:
```
MTl
2026-01-15
00 -15.2
```

Exécution:
```bash
$ weatherstats summary < examples/invalid-station-format.txt
ERROR: Invalid station code format 'MTL'
Expected format: 3-4 uppercase letters (e.g., YUL, CYUL)
Line 1: MTL
```

**4. Code de station invalide - N'existe pas**

Fichier `examples/invalid/invalid-station-unknown.txt`:
```
YZZZ
2026-01-15
00 -15.2
```

Exécution:
```bash
$ weatherstats summary < examples/invalid-station-unknown.txt
ERROR: Unknown station code 'YZZZ'

Did you mean one of these?
  YYZ  - Toronto/Lester B. Pearson Intl (ON)
  YVR  - Vancouver Intl (BC)
  YUL  - Montreal/Pierre Elliott Trudeau Intl (QC)

Use 'weatherstats list' to see all available stations.
```

**5. Format de date invalide**

Fichier `examples/invalid/invalid-date-format.txt`:
```
YUL
15-01-2026
00 -15.2
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-date-format.txt
ERROR: Invalid date format
Expected: YYYY-MM-DD
Found: 15-01-2026
Line 2: 15-01-2026
```

**6. Date impossible**

Fichier `examples/invalid/invalid-date.txt`:
```
YUL
2026-02-30
00 -15.2
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-date.txt
ERROR: Invalid date '2026-02-30'
February 2026 has only 28 days
Line 2: 2026-02-30
```

**7. Format d'observation invalide**

Fichier `examples/invalid/invalid-observation.txt`:
```
YUL
2026-01-15
00 -15.2
03 COLD
06 -18.5
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-observation.txt
ERROR: Invalid observation format
Expected: HH TEMP (e.g., 14 -5.3)
Found: 03 COLD
Line 4: 03 COLD
```

**8. Heure invalide**

Fichier `examples/invalid/invalid-hour.txt`:
```
YUL
2026-01-15
00 -15.2
25 -16.3
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-hour.txt
ERROR: Invalid hour '25'
Hour must be between 00 and 23
Line 4: 25 -16.3
```

**9. Température hors limites**

Fichier `examples/invalid/invalid-temp-low.txt`:
```
YUL
2026-01-15
00 -15.2
03 -75.5
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-temp-low.txt
ERROR: Temperature out of range: -75.5°C
Valid range: -60.0°C to +50.0°C
Line 4: 03 -75.5
```

Fichier `examples/invalid/invalid-temp-high.txt`:
```
YVR
2026-07-15
12 55.8
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/invalid-temp-high.txt
ERROR: Temperature out of range: 55.8°C
Valid range: -60.0°C to +50.0°C
Line 3: 12 55.8
```

**10. Observation dupliquée**

Fichier `examples/invalid/duplicate-hour.txt`:
```
YUL
2026-01-15
00 -15.2
03 -16.8
03 -17.1
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/duplicate-hour.txt
ERROR: Duplicate observation for hour 03
Previous observation at line 4: 03 -16.8
Duplicate at line 5: 03 -17.1
```

**11. Ordre chronologique non respecté**

Fichier `examples/invalid/unsorted-hours.txt`:
```
YUL
2026-01-15
00 -15.2
06 -18.5
03 -16.8
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/unsorted-hours.txt
ERROR: Observations must be in chronological order
Expected hour >= 06, found 03
Line 5: 03 -16.8
```

**12. Fichier vide**

Fichier `examples/invalid/empty.txt`:
```
(fichier vide)
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/empty.txt
ERROR: Empty input
A valid weather data file must contain:
  - Line 1: Station code (e.g., YUL)
  - Line 2: Date (YYYY-MM-DD)
  - Line 3+: At least one observation (HH TEMP)
```

**13. Données incomplètes - Pas de date**

Fichier `examples/invalid/incomplete-no-date.txt`:
```
YUL
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/incomplete-no-date.txt
ERROR: Incomplete data
Missing date (line 2)
Expected format: YYYY-MM-DD
```

**14. Données incomplètes - Pas d'observations**

Fichier `examples/invalid/incomplete-no-obs.txt`:
```
YUL
2026-01-15
```

Exécution:
```bash
$ weatherstats summary < examples/invalid/incomplete-no-obs.txt
ERROR: No observations found
At least one observation is required
Expected format: HH TEMP (e.g., 00 -15.2)
```

## 📦 Base de données des stations

### Source principale : (Bonus de 10%)

La liste des stations est automatiquement téléchargée depuis [le fichier CSV des stations d'Environnement Canada](https://dd.weather.gc.ca/today/climate/observations/climate_station_list_fre.csv) lors de la première compilation.

Créez un script shell `scripts/fetch_stations.sh` qui:

1. Télécharge la liste des stations depuis le site d'Environnement Canada
2. Parse les données pour extraire les codes OACI, les noms et les provinces
3. Génère automatiquement le fichier `data/stations_db.csv`

Pour mettre à jour:
```bash
make update-stations
```

Source des données:
https://dd.weather.gc.ca/today/climate/observations/climate_station_list_fre.csv


### Source de secours :

Une liste statique minimale des stations est fournie dans le projet (`data/stations_db.csv`).

**Note :** L'implémentation du script `scripts/fetch_stations.sh` est optionnelle.

## 🏗️ Architecture du programme

### Structure des fichiers

```
tp1-inf3135-hiver2026/
├── README.md                    # Documentation principale
├── Makefile                     # Automatisation de la compilation
├── .gitignore                   # Fichiers à ignorer par Git
├── .gitlab-ci.yml               # Configuration CI/CD
├── weatherstats.c               # Point d'entrée du programme
├── fetch_stations.sh            # Script de génération des stations (optionnel)
│
├── data/
│   └── station_db.txt           # base de données des stations
│
│
├── examples/                    # Fichiers d'exemples
│   ├── valid/                   # Exemples valides
│   │   ├── yul-simple.txt
│   │   ├── yyc-cold.txt
│   │   ├── yvr-spring.txt
│   │   └── yqb-complete.txt
│   │
│   └── invalid/                 # Exemples invalides
│       ├── invalid-station-format.txt
│       ├── invalid-station-unknown.txt
│       ├── invalid-date-format.txt
│       ├── invalid-date.txt
│       ├── invalid-observation.txt
│       ├── invalid-hour.txt
│       ├── invalid-temp-low.txt
│       ├── invalid-temp-high.txt
│       ├── duplicate-hour.txt
│       ├── unsorted-hours.txt
│       ├── empty.txt
│       ├── incomplete-no-date.txt
│       └── incomplete-no-obs.txt
│
└── tests/                       # Tests bats
    ├── test_commands.bats
    ├── test_parsing.bats
    ├── test_validation.bats
    ├── test_commands.bats
    ├── test_calculations.bats
    └── test_stations.bats
```

### Structures de données proposées

```c
/**
 * Structure for a single temperature observation.
 */
typedef struct {
    int hour;              /* Hour of observation (0-23) */
    double temperature;    /* Temperature in Celsius */
} Observation;

/**
 * Structure for a complete weather dataset.
 */
typedef struct {
    char station_code[5];          /* Station code (e.g., "YUL") */
    char station_name[100];        /* Full station name */
    char province[3];              /* Province code (e.g., "QC") */
    int year;                      /* Year */
    int month;                     /* Month (1-12) */
    int day;                       /* Day (1-31) */
    Observation observations[24];  /* Array of observations */
    int count;                     /* Number of observations */
} WeatherData;

/**
 * Structure for calculated statistics.
 */
typedef struct {
    double mean;         /* Average temperature */
    double median;       /* Median temperature */
    double std_dev;      /* Standard deviation */
    double min;          /* Minimum temperature */
    double max;          /* Maximum temperature */
    int min_hour;        /* Hour of minimum */
    int max_hour;        /* Hour of maximum */
} Statistics;
```

## La  compilation

Le fichier `Makefile` 

Un fichier Makefile est disponible dans le répertoire courant. Vous devez le modifer pour faciliter la compilation du  programme et l'exécution des tests. 

## Utilisation du Makefile

```bash
# Afficher l'aide
make help

# Compiler le projet (génère automatiquement les stations si nécessaire)
make

# Nettoyer les fichiers compilés
make clean

# Nettoyer tout y compris les stations générées (si applicable)
make clean

# Lancer les tests
make test
```

- **Note** : Vous devez y ajouter une cible nommé `html` de sorte que la commande `make html` transforme le fichier `README.md` en une documentation HTML à l'aide du logiciel [Pandoc](https://pandoc.org/) en utilisant le style CSS fourni dans le fichier [`misc/github-pandoc.css`](misc/github-pandoc.css)

## ✅ Tests automatisés

### Intégration continue

Un fichier `.gitlab-ci.yml` est fournit avec le dépôt. Tous vos prochains commits doivent laisser le dépôt dans un état propre. Autrement dit, le pipeline d'intégration continue s'exécute avec succès. 

- **Pénalité : -20%**

### Tests Bats
Modifiez les fichiers de test bats suivants en version git sumodule (`tests/test_commands.bats`, `tests/test_parsing.bats`, `tests/test_validation.bats`, `tests/test_calculations.bats`) et ajoutez vos propres fichiers de tests. 

## 📝 Fichier README.md

Votre fichier `README.md` doit contenir au moins les sections suivantes:

### Sections obligatoires

1. **Identification**
   - Nom et prénom
   - Code permanent
   - Courriel UQAM

2. **Description**
   - But du programme
   - Contexte d'utilisation
   - Fonctionnalités principales

3. **Compilation**
   - Commandes make disponibles
   - Dépendances requises

4. **Utilisation**
   - Synopsis des commandes
   - Exemples concrets pour chaque commande
   - Options disponibles

5. **Format des données**
   - Description détaillée du format d'entrée
   - Règles de validation
   - Exemples de fichiers valides et invalides

6. **Codes d'erreur**
   - Liste des codes de retour
   - Description de chaque type d'erreur
   - Exemples de messages d'erreur

7. **Architecture**
   - Organisation des fichiers source
   - Description des modules principaux
   - Dépendances entre modules

8. **Limitations connues**
   - Hypothèses simplificatrices
   - Cas non gérés
   - Améliorations futures possibles

9. **Tests**
   - Comment lancer les tests
   - Description de la couverture
   - Résultats attendus

10. **Références**
    - Sources documentées
    - Standards utilisés
    - Ressources externes

## Travail à faire

Afin de compléter ce travail pratique, vous devez suivre les étapes suivantes:

1. Créez un clone (*fork*) du [dépôt du projet](https://gitlab.info.uqam.ca/inf3135-sdo/tp1-inf3135-hiver2026). 
2. Votre dépôt devra se nommer **exactement** `tp1-inf3135-hiver2026` et l'URL devra être **exactement**
`https://gitlab.info.uqam.ca/utilisateur/tp1-inf3135-hiver2026`, où
`utilisateur` doit être remplacé par votre code MS de l'UQAM ou par votre nom d'utilisateur (**pénalité 50%**). 
3. La visibilité de votre projet devra être **privé** pour éviter le plagiat.
4. Donnez accès à votre dépôt aux utilisateurs `@correcteurs à venir` et `dogny_g` en mode `Maintainer`.
5. Familiarisez-vous avec le contenu du dépôt, en étudiant chacun des fichiers.
6. Commencez votre développement en versionnant fréquemment l'évolution de votre projet avec Git. La qualité de votre versionnement sera évaluée, il est donc important de bien décomposer votre travail en petites étapes, illustrées par des *commits* atomiques et ayant un message cohérent et d'utiliser des branches de fonctionnalités. Autrement dit, vous ne devez pas développer directement sur la branche principale (`Master`|`Main`) 
7. Complétez le fichier `README.md` en respectant le format Markdown.
8. Complétez le programme [`weatherstats.c`](./weatherstats.c).
9. Complétez le script shell [`fetch_stations.sh`](./script/fetch_stations.sh) (**Optionnel**).
10. Complétez le fichier `Makefile`.
11. Modifiez les fichiers de tests bats en version git submodule et ajoutez vos propres fichiers de tests.
12. Vous devez également installer les sous-modules Git permettant d'utiliser Bats.

Pour cela, il suffit d'entrer la commande

```sh
$ git submodule update --init
```

## Remise
- Dépôt GitLab : `https://gitlab.info.uqam.ca/<utilisateur>/tp1-inf3135-hiver2026`
- Seule la branche principale ( `master` ou `main`) sera corrigée.
- Remise automatique le **Dimanche 22 février 2026 à 23h55**.
- Important : Tous les commits après cette date ne seront pas considérés

## 📊 Grille de correction

### Total: 100 points

#### 1. Fonctionnalité (50 points)

| Critère | Points | Description |
|---------|--------|-------------|
| **Compilation** | 5 | Programme compile sans erreur ni warning |
| **Commande `summary`** | 10 | Affiche résumé avec toutes les statistiques correctes |
| **Commande `report`** | 10 | Rapport détaillé avec changements et tendance |
| **Commande `range`** | 5 | Affiche min/max correctement |
| **Commande `info`** | 5 | Métadonnées et couverture correctes |
| **Commande `list`** | 3 | Liste toutes les stations par province |
| **Parsing** | 5 | Lit et parse correctement tous les formats valides |
| **Validation** | 5 | Détecte toutes les erreurs de format et de données |
| **Codes d'erreur** | 2 | Codes de retour corrects (0, 1, 2) |

#### 2. Qualité du code (10 points)

| Critère | Points | Description |
|---------|--------|-------------|
| **Structure ** | 4 | Code bien décomposé en fonctions |
| **Lisibilité** | 2 | Indentation, nommage, style cohérent |
| **Robustesse** | 2 | Gestion des erreurs, validation des entrées |
| **Bonnes pratiques** | 2 | Pas de code dupliqué, constantes nommées |


#### 3. Documentation (10 points)

| Critère | Points | Description |
|---------|--------|-------------|
| **README.md** | 7 | Complet, bien formaté, informations claires |
| **Docstrings** | 2 | Toutes les fonctions documentées |
| **Qualité de la langue** | 1 | Français correct, pas de fautes |

#### 4. Utilisation de Git (10 points)

| Critère | Points | Description |
|---------|--------|-------------|
| **Historique des commits** | 8 | utilise des branches, merge request, Commits atomiques, Messages de commit clairs et bien formatés |
| **.gitignore** | 2 | Complet, aucun fichier généré versionné |


#### 5. Tests et automatisation (20 points)

| Critère | Points | Description |
|---------|--------|-------------|
| **Tests bats** | 15 | Toutes les cibles fonctionnent correctement |
| **Makefile** | 5 | Toutes les cibles fonctionnent correctement |


### Résumé de la grille

| Catégorie | Points | Poids |
|-----------|--------|-------|
| Fonctionnalité | 50 | 50% |
| Qualité du code | 10 | 10% |
| Documentation | 10 | 10% |
| Utilisation de Git | 10 | 10% |
| Tests et automatisation | 20 | 20% |
| **TOTAL** | **100** | **100%** |

**Bonus :** 10% (script `fetch_stations.sh` fonctionnel, génère les stations correctement)


