# WeatherStats - Analyse de données météorologiques canadiennes

## 👤 Identification

- **Nom :** Kalkoye Soumana Dit Fodo, Myriam
- **Code permanent :** KALM78350609
- **Courriel :** kalkoye_soumana_dit_fodo.myriam@courrier.uqam.ca
- **Cours :** INF3135 - Construction et maintenance de logiciels
- **Session :** Hiver 2026

## 📋 Description

`weatherstats` est un outil en ligne de commande développé en langage C qui permet d'analyser des données météorologiques canadiennes provenant de stations automatisées d'Environnement et Changement climatique Canada (ECCC).

Le programme lit des fichiers de données de température au format texte depuis l'entrée standard et produit différents rapports statistiques selon la commande spécifiée. Il permet notamment de calculer des statistiques (moyenne, médiane, écart-type), d'afficher un rapport détaillé heure par heure, de consulter les températures extrêmes d'une journée et d'obtenir les métadonnées d'une station météorologique.

**Fonctionnalités principales :**
- Résumé statistique des températures (moyenne, médiane, écart-type)
- Rapport détaillé heure par heure avec tendance
- Affichage des températures minimale et maximale
- Informations sur la station et qualité des données
- Liste de toutes les stations canadiennes disponibles
- Validation complète des données en entrée

## 🔧 Compilation

### Prérequis

- **gcc** — compilateur C (standard C11)
- **make** — outil d'automatisation de la compilation
- **bats** — framework de tests (inclus comme sous-module Git)
- **pandoc** — pour la génération de la documentation HTML

### Instructions

Cloner le dépôt avec les sous-modules :

```bash
git clone https://gitlab.info.uqam.ca/kalkoye_soumana_dit_fodo.myriam/tp1-inf3135-hiver2026
cd tp1-inf3135-hiver2026
git submodule update --init
```

Compiler le programme :

```bash
make
```

### Commandes Make disponibles

| Commande      | Description                                      |
|---------------|--------------------------------------------------|
| `make`        | Compile l'exécutable `weatherstats`              |
| `make clean`  | Supprime les fichiers générés (binaire, HTML)    |
| `make test`   | Lance tous les tests automatisés avec Bats       |
| `make html`   | Génère la documentation HTML depuis le README.md |
| `make help`   | Affiche l'aide sur les commandes disponibles     |

## 🚀 Utilisation

### Synopsis

```bash
weatherstats <commande> [fichier]
```

Les données peuvent être fournies de trois façons :

```bash
# Via redirection
./weatherstats summary < examples/valid/yul-simple.txt

# Via pipe
cat examples/valid/yul-simple.txt | ./weatherstats summary

# Via argument fichier
./weatherstats summary examples/valid/yul-simple.txt
```

### Commandes disponibles

#### `summary` - Résumé statistique

Calcule et affiche la moyenne, la médiane et l'écart-type des températures de la journée.

```bash
./weatherstats summary < examples/valid/yul-simple.txt
```

**Exemple de sortie :**

```
========================================
WEATHER SUMMARY
========================================
Station: YUL (Montreal/Pierre Elliott Trudeau Intl)
Province: QC
Date: 2026-01-15 (Thursday)
Observations: 8

Temperature Statistics:
  Mean:     -16.85°C
  Median:   -17.30°C
  Std Dev:   2.49°C

Period: 00:00 to 21:00 (21 hours)
========================================
```

#### `report` - Rapport détaillé

Affiche un tableau heure par heure avec le changement de température et le statut, suivi de la tendance générale.

```bash
./weatherstats report < examples/valid/yyc-cold.txt
```

**Exemple de sortie :**

```
WEATHER REPORT - YYC (Calgary Intl)
Date: 2026-01-20 (Tuesday)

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

#### `range` - Températures extrêmes

Affiche rapidement les températures minimale et maximale de la journée.

```bash
./weatherstats range < examples/valid/yvr-spring.txt
```

**Exemple de sortie :**

```
Station: YVR (Vancouver Intl)
Province: BC
Date: 2026-03-21 (Saturday)

Coldest: 6.2°C at 06:00
Warmest: 12.3°C at 12:00
Daily range: 6.1°C
```

#### `info` - Informations de la station

Affiche les métadonnées de la station et un bilan de la qualité des données.

```bash
./weatherstats info < examples/valid/yqb-complete.txt
```

**Exemple de sortie :**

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

#### `list` - Liste des stations

Affiche toutes les stations météorologiques disponibles, groupées par province.

```bash
./weatherstats list
```

**Exemple de sortie :**

```
Available Canadian Weather Stations:
=====================================

QC (Quebec):
  YUL    Montreal/Pierre Elliott Trudeau Intl
  CYUL   Montreal/Pierre Elliott Trudeau Intl
  YQB    Quebec/Jean Lesage Intl
  CYQB   Quebec/Jean Lesage Intl

Total: 40 stations across Canada
```

## 📊 Format des données

### Structure d'un fichier

Chaque fichier météorologique est un fichier texte structuré ainsi :

```
<CODE_STATION>
<AAAA-MM-JJ>
<HH> <TEMP>
<HH> <TEMP>
...
```

### Exemple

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

### Règles de validation

| Élément | Règle |
|---------|-------|
| Code de station | 3 ou 4 lettres majuscules, doit exister dans la base de données |
| Date | Format `AAAA-MM-JJ`, date valide du calendrier grégorien |
| Heure | Entier entre `00` et `23` inclusivement |
| Température | Décimal entre `-60.0°C` et `+50.0°C` |
| Ordre | Les heures doivent être en ordre strictement croissant |
| Doublons | Chaque heure ne peut apparaître qu'une seule fois |
| Observations | Au moins une observation est requise |

## ⚠️ Codes d'erreur

| Code | Signification |
|------|---------------|
| `0`  | Succès |
| `1`  | Erreur d'utilisation (commande manquante ou inconnue) |
| `2`  | Erreur de données (format ou contenu invalide) |

**Exemples de messages d'erreur :**

```bash
# Commande manquante
$ ./weatherstats
ERROR: Missing command
Usage: weatherstats <command>
Available commands: summary, report, range, info, list

# Commande inconnue
$ ./weatherstats analyze
ERROR: Unknown command 'analyze'
Available commands: summary, report, range, info, list

# Station inconnue
$ ./weatherstats summary < examples/invalid/invalid-station-unknown.txt
ERROR: Unknown station code 'YZZZ'
Did you mean one of these?
  YUL  - Montreal/Pierre Elliott Trudeau Intl (QC)
  YYZ  - Toronto/Lester B. Pearson Intl (ON)
  YVR  - Vancouver Intl (BC)

# Température hors limites
$ ./weatherstats summary < examples/invalid/invalid-temp-low.txt
ERROR: Temperature out of range: -75.5°C
Valid range: -60.0°C to +50.0°C
Line 4: 03 -75.5

# Fichier vide
$ ./weatherstats summary < examples/invalid/empty.txt
ERROR: Empty input
A valid weather data file must contain:
  - Line 1: Station code (e.g., YUL)
  - Line 2: Date (YYYY-MM-DD)
  - Line 3+: At least one observation (HH TEMP)
```

## 🏗️ Architecture

Le projet est organisé comme suit :

```
tp1-inf3135-hiver2026/
├── README.md                  # Documentation principale
├── Makefile                   # Automatisation de la compilation
├── .gitignore                 # Fichiers à ignorer par Git
├── .gitlab-ci.yml             # Configuration CI/CD
├── weatherstats.c             # Code source complet du programme
├── fetch_stations.sh          # Script de génération des stations (non implémenté)
│
├── data/
│   └── stations_db.txt        # Base de données statique des stations
│
├── misc/
│   └── github-pandoc.css      # Feuille de style CSS pour la documentation HTML
│
├── examples/
│   ├── valid/                 # Fichiers d'exemples valides
│   │   ├── yul-simple.txt
│   │   ├── yyc-cold.txt
│   │   ├── yvr-spring.txt
│   │   └── yqb-complete.txt
│   └── invalid/               # Fichiers d'exemples invalides
│       ├── empty.txt
│       ├── duplicate-hour.txt
│       ├── unsorted-hours.txt
│       ├── incomplete-no-date.txt
│       ├── incomplete-no-obs.txt
│       ├── invalid-date-format.txt
│       ├── invalid-date.txt
│       ├── invalid-hour.txt
│       ├── invalid-observation.txt
│       ├── invalid-station-format.txt
│       ├── invalid-station-unknown.txt
│       ├── invalid-temp-high.txt
│       └── invalid-temp-low.txt
│
└── tests/
    ├── test_commands.bats     # Tests des commandes principales
    ├── test_parsing.bats      # Tests de la lecture des données
    ├── test_validation.bats   # Tests de la validation des erreurs
    ├── test_calculations.bats # Tests des calculs statistiques
    └── test_stations.bats     # Tests de la base de données des stations
```

**Description des modules du fichier `weatherstats.c` :**

- **Fonctions utilitaires — Stations** : lecture du fichier `stations_db.txt`, recherche et tri des stations
- **Fonctions utilitaires — Date** : validation des dates, calcul du jour de la semaine
- **Lecture et validation** : parsing et validation complète des données depuis stdin
- **Fonctions utilitaires — Calculs** : tri, statut de température
- **Commandes** : `cmd_summary`, `cmd_report`, `cmd_range`, `cmd_info`, `cmd_list`
- **Fonction principale** : gestion des arguments et dispatch des commandes

## 📦 Base de données des stations

La base de données des stations est un fichier texte au format CSV situé dans `data/stations_db.txt`. Elle contient les codes OACI, les noms et les provinces des stations canadiennes.

**Format :**
```
CODE,NAME,PROVINCE
YUL,Montreal/Pierre Elliott Trudeau Intl,QC
YYZ,Toronto/Lester B. Pearson Intl,ON
...
```

Le script `fetch_stations.sh` permettrait de mettre à jour cette liste automatiquement depuis le site d'Environnement Canada, mais n'est pas implémenté dans cette version.

## ✅ Tests

Le projet inclut une suite de tests automatisés avec [Bats](https://github.com/bats-core/bats-core) (Bash Automated Testing System), installé comme sous-module Git.

### Lancer tous les tests

```bash
make test
```

### Lancer des tests spécifiques

```bash
# Un seul fichier de tests
bats/bats-core/bin/bats tests/test_commands.bats

# Plusieurs fichiers
bats/bats-core/bin/bats tests/test_commands.bats tests/test_validation.bats
```

### Couverture des tests

| Fichier | Description | Nombre de tests |
|---------|-------------|-----------------|
| `test_commands.bats`     | Commandes principales et codes de retour | 9  |
| `test_parsing.bats`      | Lecture et parsing des données valides   | 7  |
| `test_validation.bats`   | Détection de toutes les erreurs          | 14 |
| `test_calculations.bats` | Calculs statistiques (mean, median, etc.)| 10 |
| `test_stations.bats`     | Base de données des stations             | 8  |
| **Total**                |                                          | **48** |

**Note :** Le test `Can regenerate station data` dans `test_stations.bats` est désactivé car il dépend du script `fetch_stations.sh` qui n'est pas implémenté.

## 🔍 Limitations connues

- Le programme ne supporte qu'un seul fichier de données à la fois
- Le script `fetch_stations.sh` n'est pas implémenté ; la base de données des stations est statique
- La base de données contient uniquement les stations principales (40 stations)
- Le programme lit uniquement depuis stdin (pas de support d'argument fichier direct pour toutes les commandes)

## 📚 Références

- [Environnement et Changement climatique Canada](https://www.canada.ca/fr/environnement-changement-climatique.html)
- [Bats-core — Bash Automated Testing System](https://github.com/bats-core/bats-core)
- [Algorithme de Tomohiko Sakamoto](https://en.wikipedia.org/wiki/Determination_of_the_day_of_the_week) — calcul du jour de la semaine
- [Standard C11 — ISO/IEC 9899:2011](https://www.iso.org/standard/57853.html)
- [Pandoc — Universal Document Converter](https://pandoc.org/)

## 📜 Licence

Ce projet est réalisé dans le cadre du cours INF3135 à l'UQAM. Tous droits réservés.
