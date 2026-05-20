/**
 * @file    weatherstats.c
 * @brief   Outil d'analyse de données météorologiques canadiennes.
 *
 * Ce programme lit des fichiers de données météorologiques au format texte
 * et produit différents rapports statistiques selon la commande spécifiée.
 *
 * Usage : weatherstats <commande> [fichier]
 * Commandes disponibles : summary, report, range, info, list
 *
 * @author  Kalkoye Soumana Dit Fodo Myriam
 * code permanent :KALM78350609
 * @version 1.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

/* ============================================================
 * Constantes
 * ============================================================ */

#define MAX_STATIONS      100   /* Nombre maximal de stations en mémoire    */
#define MAX_OBSERVATIONS   24   /* Nombre maximal d'observations par journée */

#define STATIONS_FILE "data/stations_db.txt"  /* Chemin vers la base de données */

#define TEMP_MIN  -60.0   /* Température minimale valide (°C) */
#define TEMP_MAX   50.0   /* Température maximale valide (°C) */
#define HEURE_MAX    23   /* Heure maximale valide            */

#define SEUIL_EXTREME_COLD  -25.0  /* Seuil pour le statut EXTREME COLD          */
#define SEUIL_VERY_COLD     -15.0  /* Seuil pour le statut VERY COLD             */
#define SEUIL_COLD           -5.0  /* Seuil pour le statut COLD                  */
#define SEUIL_MILD            5.0  /* Seuil pour le statut MILD                  */
#define SEUIL_WARM           15.0  /* Seuil pour le statut WARM                  */
#define SEUIL_HOT            25.0  /* Seuil pour le statut HOT                   */

#define SEUIL_TENDANCE        0.5  /* Seuil pour déterminer la tendance           */
#define COUVERTURE_COMPLETE   24   /* Nombre d'observations pour une couverture complète */
#define COUVERTURE_PARTIELLE  12   /* Nombre minimal d'observations pour PARTIAL  */

/* ============================================================
 * Structures de données
 * ============================================================ */

/**
 * Structure représentant une station météorologique.
 */
typedef struct {
    char code[5];       /* Code OACI (ex: "YUL")     */
    char name[100];     /* Nom complet de la station  */
    char province[3];   /* Code de province (ex: "QC") */
} Station;

/**
 * Structure représentant une seule observation de température.
 */
typedef struct {
    int    heure;        /* Heure de l'observation (0-23)    */
    double temperature;  /* Température en degrés Celsius    */
} Observation;

/**
 * Structure représentant un jeu complet de données météorologiques.
 */
typedef struct {
    char        code_station[5];               /* Code de la station (ex: "YUL")  */
    char        nom_station[100];              /* Nom complet de la station        */
    char        province[3];                   /* Code de la province (ex: "QC")   */
    int         annee;                               /* Année                                */
    int         mois;                                /* Mois (1-12)                          */
    int         jour;                                /* Jour (1-31)                          */
    Observation observations[MAX_OBSERVATIONS];      /* Tableau des observations             */
    int         nb_observations;                     /* Nombre d'observations                */
} DonneesMeteo;

/**
 * Structure représentant les statistiques calculées.
 */
typedef struct {
    double moyenne;      /* Température moyenne      */
    double mediane;      /* Médiane des températures */
    double ecart_type;   /* Écart-type               */
    double min;          /* Température minimale     */
    double max;          /* Température maximale     */
    int    heure_min;    /* Heure du minimum         */
    int    heure_max;    /* Heure du maximum         */
} Statistiques;

/* ============================================================
 * Prototypes des fonctions
 * ============================================================ */

/* Fonctions utilitaires — Stations */
const char *obtenir_nom_province(const char *code);
int         lire_stations(Station stations[], int max);
int         comparer_stations(const void *a, const void *b);
int         est_format_station_valide(const char *code);
int         trouver_station(Station stations[], int nb, const char *code, Station *resultat);

/* Fonctions utilitaires — Date */
int         est_annee_bissextile(int annee);
int         jours_dans_mois(int annee, int mois);
const char *jour_de_la_semaine(int annee, int mois, int jour);

/* Lecture et validation */
int         lire_et_valider(Station stations[], int nb_stations, DonneesMeteo *donnees);

/* Commandes */
void        cmd_list(Station stations[], int nb);
void        cmd_range(DonneesMeteo *donnees);
void        cmd_info(DonneesMeteo *donnees);
void        cmd_summary(DonneesMeteo *donnees);
void        cmd_report(DonneesMeteo *donnees);

/* Fonctions utilitaires — Calculs */
int         comparer_doubles(const void *a, const void *b);
const char *obtenir_statut_temperature(double temp);

/* ============================================================
 * Fonctions utilitaires — Stations
 * ============================================================ */

/**
 * Retourne le nom complet d'une province à partir de son code.
 *
 * @param code  Code de la province (ex: "QC")
 * @return      Nom complet de la province, ou "Unknown" si inconnu
 */
const char *obtenir_nom_province(const char *code) {
    if (strcmp(code, "AB") == 0) return "Alberta";
    if (strcmp(code, "BC") == 0) return "British Columbia";
    if (strcmp(code, "MB") == 0) return "Manitoba";
    if (strcmp(code, "NB") == 0) return "New Brunswick";
    if (strcmp(code, "NL") == 0) return "Newfoundland and Labrador";
    if (strcmp(code, "NS") == 0) return "Nova Scotia";
    if (strcmp(code, "NT") == 0) return "Northwest Territories";
    if (strcmp(code, "ON") == 0) return "Ontario";
    if (strcmp(code, "QC") == 0) return "Quebec";
    if (strcmp(code, "SK") == 0) return "Saskatchewan";
    if (strcmp(code, "YT") == 0) return "Yukon";
    return "Unknown";
}

/**
 * Lit le fichier de stations et remplit le tableau fourni.
 *
 * @param stations  Tableau à remplir
 * @param max       Nombre maximum de stations à lire
 * @return          Nombre de stations lues, ou -1 en cas d'erreur d'ouverture
 */
int lire_stations(Station stations[], int max) {
    FILE *fichier = fopen(STATIONS_FILE, "r");
    if (fichier == NULL) {
        return -1;
    }

    char ligne[256];
    int  nb = 0;

    /* Ignorer la première ligne (en-tête CSV) */
    fgets(ligne, sizeof(ligne), fichier);

    /* Lire chaque ligne suivante au format CSV : CODE,NAME,PROVINCE */
    while (fgets(ligne, sizeof(ligne), fichier) != NULL && nb < max) {
        if (sscanf(ligne, "%4[^,],%99[^,],%2s",
                   stations[nb].code,
                   stations[nb].name,
                   stations[nb].province) == 3) {
            nb++;
        }
    }

    fclose(fichier);
    return nb;
}

/**
 * Fonction de comparaison pour trier les stations par province puis par code.
 * Utilisée avec qsort().
 *
 * @param a  Pointeur vers la première station
 * @param b  Pointeur vers la deuxième station
 * @return   Valeur négative, nulle ou positive selon l'ordre
 */
int comparer_stations(const void *a, const void *b) {
    const Station *sa = (const Station *)a;
    const Station *sb = (const Station *)b;
    int cmp = strcmp(sa->province, sb->province);
    if (cmp != 0) return cmp;
    return strcmp(sa->code, sb->code);
}

/**
 * Vérifie si le code de station respecte le format attendu (3-4 lettres majuscules).
 *
 * @param code  Code à vérifier
 * @return      1 si le format est valide, 0 sinon
 */
int est_format_station_valide(const char *code) {
    int longueur = strlen(code);
    if (longueur < 3 || longueur > 4) return 0;
    for (int i = 0; i < longueur; i++) {
        if (!isupper((unsigned char)code[i])) return 0;
    }
    return 1;
}

/**
 * Recherche une station dans le tableau par son code.
 *
 * @param stations  Tableau des stations
 * @param nb        Nombre de stations dans le tableau
 * @param code      Code de la station à chercher
 * @param resultat  Station trouvée (paramètre de sortie)
 * @return          1 si la station est trouvée, 0 sinon
 */
int trouver_station(Station stations[], int nb, const char *code, Station *resultat) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(stations[i].code, code) == 0) {
            *resultat = stations[i];
            return 1;
        }
    }
    return 0;
}

/* ============================================================
 * Fonctions utilitaires — Date
 * ============================================================ */

/**
 * Vérifie si une année est bissextile selon le calendrier grégorien.
 *
 * @param annee  Année à vérifier
 * @return       1 si l'année est bissextile, 0 sinon
 */
int est_annee_bissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}

/**
 * Retourne le nombre de jours dans un mois donné.
 *
 * @param annee  Année (pour gérer les années bissextiles)
 * @param mois   Mois (1-12)
 * @return       Nombre de jours dans le mois, ou 0 si le mois est invalide
 */
int jours_dans_mois(int annee, int mois) {
    int jours[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mois < 1 || mois > 12) return 0;
    if (mois == 2 && est_annee_bissextile(annee)) return 29;
    return jours[mois];
}

/**
 * Retourne le nom du jour de la semaine pour une date donnée.
 * Utilise l'algorithme de Tomohiko Sakamoto.
 *
 * @param annee  Année
 * @param mois   Mois (1-12)
 * @param jour   Jour du mois
 * @return       Nom du jour en anglais
 */
const char *jour_de_la_semaine(int annee, int mois, int jour) {
    static int         t[]    = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    static const char *jours[] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                                   "Thursday", "Friday", "Saturday"};
    if (mois < 3) annee--;
    int indice = (annee + annee/4 - annee/100 + annee/400 + t[mois-1] + jour) % 7;
    return jours[indice];
}

/* ============================================================
 * Lecture et validation des données depuis stdin
 * ============================================================ */

/**
 * Lit et valide les données météorologiques depuis stdin.
 * Vérifie le code de station, la date et chaque observation.
 * En cas d'erreur, affiche un message détaillé sur stderr.
 *
 * @param stations    Tableau des stations disponibles
 * @param nb_stations Nombre de stations dans le tableau
 * @param donnees     Structure à remplir avec les données lues (paramètre de sortie)
 * @return            0 si succès, 2 si erreur de données
 */
int lire_et_valider(Station stations[], int nb_stations, DonneesMeteo *donnees) {
    char ligne[256];
    int  num_ligne = 0;

    /* ---- Ligne 1 : code de station ---- */
    if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
        fprintf(stderr, "ERROR: Empty input\n");
        fprintf(stderr, "A valid weather data file must contain:\n");
        fprintf(stderr, "  - Line 1: Station code (e.g., YUL)\n");
        fprintf(stderr, "  - Line 2: Date (YYYY-MM-DD)\n");
        fprintf(stderr, "  - Line 3+: At least one observation (HH TEMP)\n");
        return 2;
    }
    num_ligne++;
    ligne[strcspn(ligne, "\r\n")] = '\0';

    /* Vérifier le format du code (3-4 lettres majuscules) */
    if (!est_format_station_valide(ligne)) {
        fprintf(stderr, "ERROR: Invalid station code format '%s'\n", ligne);
        fprintf(stderr, "Expected format: 3-4 uppercase letters (e.g., YUL, CYUL)\n");
        fprintf(stderr, "Line 1: %s\n", ligne);
        return 2;
    }

    /* Chercher la station dans la base de données */
    Station station_trouvee;
    if (!trouver_station(stations, nb_stations, ligne, &station_trouvee)) {
        fprintf(stderr, "ERROR: Unknown station code '%s'\n", ligne);
        fprintf(stderr, "\nDid you mean one of these?\n");
        int nb_suggestions = 0;
        for (int i = 0; i < nb_stations && nb_suggestions < 3; i++) {
            if (strlen(stations[i].code) == 3) {
                fprintf(stderr, "  %s  - %s (%s)\n",
                        stations[i].code, stations[i].name, stations[i].province);
                nb_suggestions++;
            }
        }
        fprintf(stderr, "\nUse 'weatherstats list' to see all available stations.\n");
        return 2;
    }

    strcpy(donnees->code_station, station_trouvee.code);
    strcpy(donnees->nom_station,  station_trouvee.name);
    strcpy(donnees->province,     station_trouvee.province);

    /* ---- Ligne 2 : date ---- */
    if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
        fprintf(stderr, "ERROR: Incomplete data\n");
        fprintf(stderr, "Missing date (line 2)\n");
        fprintf(stderr, "Expected format: YYYY-MM-DD\n");
        return 2;
    }
    num_ligne++;
    ligne[strcspn(ligne, "\r\n")] = '\0';

    /* Vérifier le format strict AAAA-MM-JJ (exactement 10 caractères) */
    if (strlen(ligne) != 10 ||
        !isdigit((unsigned char)ligne[0]) || !isdigit((unsigned char)ligne[1]) ||
        !isdigit((unsigned char)ligne[2]) || !isdigit((unsigned char)ligne[3]) ||
        ligne[4] != '-' ||
        !isdigit((unsigned char)ligne[5]) || !isdigit((unsigned char)ligne[6]) ||
        ligne[7] != '-' ||
        !isdigit((unsigned char)ligne[8]) || !isdigit((unsigned char)ligne[9])) {
        fprintf(stderr, "ERROR: Invalid date format\n");
        fprintf(stderr, "Expected: YYYY-MM-DD\n");
        fprintf(stderr, "Found: %s\n", ligne);
        fprintf(stderr, "Line 2: %s\n", ligne);
        return 2;
    }

    int annee, mois, jour;
    sscanf(ligne, "%d-%d-%d", &annee, &mois, &jour);

    /* Vérifier que la date est valide selon le calendrier grégorien */
    if (mois < 1 || mois > 12 || jour < 1 || jour > jours_dans_mois(annee, mois)) {
        static const char *noms_mois[] = {
            "", "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };
        fprintf(stderr, "ERROR: Invalid date '%s'\n", ligne);
        if (mois >= 1 && mois <= 12) {
            fprintf(stderr, "%s %d has only %d days\n",
                    noms_mois[mois], annee, jours_dans_mois(annee, mois));
        }
        fprintf(stderr, "Line 2: %s\n", ligne);
        return 2;
    }

    donnees->annee = annee;
    donnees->mois  = mois;
    donnees->jour  = jour;

    /* ---- Lignes suivantes : observations ---- */
    donnees->nb_observations = 0;
    int heure_precedente    = -1;
    int ligne_obs_precedente = 0;

    while (fgets(ligne, sizeof(ligne), stdin) != NULL) {
        num_ligne++;
        ligne[strcspn(ligne, "\r\n")] = '\0';

        /* Ignorer les lignes vides */
        if (strlen(ligne) == 0) continue;

        int    heure;
        double temperature;

        /* Vérifier le format de l'observation (HH TEMP) */
        if (sscanf(ligne, "%d %lf", &heure, &temperature) != 2) {
            fprintf(stderr, "ERROR: Invalid observation format\n");
            fprintf(stderr, "Expected: HH TEMP (e.g., 14 -5.3)\n");
            fprintf(stderr, "Found: %s\n", ligne);
            fprintf(stderr, "Line %d: %s\n", num_ligne, ligne);
            return 2;
        }

        /* Vérifier que l'heure est entre 0 et HEURE_MAX */
        if (heure < 0 || heure > HEURE_MAX) {
            fprintf(stderr, "ERROR: Invalid hour '%d'\n", heure);
            fprintf(stderr, "Hour must be between 00 and 23\n");
            fprintf(stderr, "Line %d: %s\n", num_ligne, ligne);
            return 2;
        }

        /* Vérifier que la température est dans les limites acceptables */
        if (temperature < TEMP_MIN || temperature > TEMP_MAX) {
            fprintf(stderr, "ERROR: Temperature out of range: %.1f°C\n", temperature);
            fprintf(stderr, "Valid range: -60.0°C to +50.0°C\n");
            fprintf(stderr, "Line %d: %s\n", num_ligne, ligne);
            return 2;
        }

        /* Vérifier les doublons d'heure */
        if (heure == heure_precedente) {
            fprintf(stderr, "ERROR: Duplicate observation for hour %02d\n", heure);
            fprintf(stderr, "Previous observation at line %d: %02d %.1f\n",
                    ligne_obs_precedente, heure_precedente,
                    donnees->observations[donnees->nb_observations - 1].temperature);
            fprintf(stderr, "Duplicate at line %d: %s\n", num_ligne, ligne);
            return 2;
        }

        /* Vérifier l'ordre chronologique strict */
        if (heure < heure_precedente) {
            fprintf(stderr, "ERROR: Observations must be in chronological order\n");
            fprintf(stderr, "Expected hour >= %02d, found %02d\n", heure_precedente, heure);
            fprintf(stderr, "Line %d: %s\n", num_ligne, ligne);
            return 2;
        }

        /* Ajouter l'observation au tableau */
        donnees->observations[donnees->nb_observations].heure       = heure;
        donnees->observations[donnees->nb_observations].temperature = temperature;
        donnees->nb_observations++;
        heure_precedente     = heure;
        ligne_obs_precedente = num_ligne;
    }

    /* Vérifier qu'il y a au moins une observation */
    if (donnees->nb_observations == 0) {
        fprintf(stderr, "ERROR: No observations found\n");
        fprintf(stderr, "At least one observation is required\n");
        fprintf(stderr, "Expected format: HH TEMP (e.g., 00 -15.2)\n");
        return 2;
    }

    return 0;
}

/* ============================================================
 * Fonctions utilitaires — Calculs
 * ============================================================ */

/**
 * Fonction de comparaison pour trier un tableau de doubles.
 * Utilisée avec qsort() pour le calcul de la médiane.
 *
 * @param a  Pointeur vers le premier double
 * @param b  Pointeur vers le deuxième double
 * @return   Valeur négative, nulle ou positive selon l'ordre
 */
int comparer_doubles(const void *a, const void *b) {
    double da = *(const double *)a;
    double db = *(const double *)b;
    if (da < db) return -1;
    if (da > db) return  1;
    return 0;
}

/**
 * Retourne le statut textuel correspondant à une température donnée.
 *
 * @param temp  Température en degrés Celsius
 * @return      Statut textuel (ex: "EXTREME COLD", "WARM", etc.)
 */
const char *obtenir_statut_temperature(double temp) {
    if (temp < SEUIL_EXTREME_COLD) return "EXTREME COLD";
    if (temp < SEUIL_VERY_COLD)    return "VERY COLD";
    if (temp < SEUIL_COLD)         return "COLD";
    if (temp < SEUIL_MILD)         return "MILD";
    if (temp < SEUIL_WARM)         return "WARM";
    if (temp < SEUIL_HOT)          return "HOT";
    return "VERY HOT";
}

/* ============================================================
 * Commandes
 * ============================================================ */

/**
 * Affiche la liste de toutes les stations groupées par province.
 *
 * @param stations  Tableau des stations
 * @param nb        Nombre de stations dans le tableau
 */
void cmd_list(Station stations[], int nb) {
    /* Trier les stations par province puis par code */
    qsort(stations, nb, sizeof(Station), comparer_stations);

    printf("Available Canadian Weather Stations:\n");
    printf("=====================================\n");

    char province_courante[3] = "";

    for (int i = 0; i < nb; i++) {
        /* Afficher un titre de section à chaque changement de province */
        if (strcmp(stations[i].province, province_courante) != 0) {
            strcpy(province_courante, stations[i].province);
            printf("\n%s (%s):\n", province_courante,
                   obtenir_nom_province(province_courante));
        }
        printf("  %-6s %s\n", stations[i].code, stations[i].name);
    }

    printf("\nTotal: %d stations across Canada\n", nb);
}

/**
 * Affiche les températures minimale et maximale de la journée avec leurs heures.
 *
 * @param donnees  Données météorologiques validées
 */
void cmd_range(DonneesMeteo *donnees) {
    double temp_min  = donnees->observations[0].temperature;
    double temp_max  = donnees->observations[0].temperature;
    int    heure_min = donnees->observations[0].heure;
    int    heure_max = donnees->observations[0].heure;

    for (int i = 1; i < donnees->nb_observations; i++) {
        if (donnees->observations[i].temperature < temp_min) {
            temp_min  = donnees->observations[i].temperature;
            heure_min = donnees->observations[i].heure;
        }
        if (donnees->observations[i].temperature > temp_max) {
            temp_max  = donnees->observations[i].temperature;
            heure_max = donnees->observations[i].heure;
        }
    }

    printf("Station: %s (%s)\n", donnees->code_station, donnees->nom_station);
    printf("Province: %s\n", donnees->province);
    printf("Date: %04d-%02d-%02d (%s)\n",
           donnees->annee, donnees->mois, donnees->jour,
           jour_de_la_semaine(donnees->annee, donnees->mois, donnees->jour));
    printf("\n");
    printf("Coldest: %.1f°C at %02d:00\n", temp_min, heure_min);
    printf("Warmest: %.1f°C at %02d:00\n", temp_max, heure_max);
    printf("Daily range: %.1f°C\n", temp_max - temp_min);
}

/**
 * Affiche les métadonnées de la station et un bilan de la qualité des données.
 *
 * @param donnees  Données météorologiques validées
 */
void cmd_info(DonneesMeteo *donnees) {
    double temp_min = donnees->observations[0].temperature;
    double temp_max = donnees->observations[0].temperature;

    for (int i = 1; i < donnees->nb_observations; i++) {
        if (donnees->observations[i].temperature < temp_min) {
            temp_min = donnees->observations[i].temperature;
        }
        if (donnees->observations[i].temperature > temp_max) {
            temp_max = donnees->observations[i].temperature;
        }
    }

    /* Calculer le pourcentage de couverture (sur 24 heures) */
    int couverture_pct = (donnees->nb_observations * 100) / COUVERTURE_COMPLETE;

    /* Déterminer le statut selon le nombre d'observations */
    const char *statut;
    if (donnees->nb_observations == COUVERTURE_COMPLETE) {
        statut = "COMPLETE";
    } else if (donnees->nb_observations >= COUVERTURE_PARTIELLE) {
        statut = "PARTIAL";
    } else {
        statut = "SPARSE";
    }

    /* Déterminer la présence de trous dans les données */
    const char *ecarts = (donnees->nb_observations == COUVERTURE_COMPLETE) ? "None" : "Yes";

    printf("STATION INFORMATION\n");
    printf("===================\n");
    printf("Code: %s\n",      donnees->code_station);
    printf("Name: %s\n",      donnees->nom_station);
    printf("Province: %s\n",  donnees->province);
    printf("Date: %04d-%02d-%02d (%s)\n",
           donnees->annee, donnees->mois, donnees->jour,
           jour_de_la_semaine(donnees->annee, donnees->mois, donnees->jour));
    printf("\n");
    printf("Data Quality:\n");
    printf("  Total hours: %d\n",        donnees->nb_observations);
    printf("  Coverage: %d%% (%d/24)\n", couverture_pct, donnees->nb_observations);
    printf("  Gaps: %s\n",               ecarts);
    printf("  Status: %s\n",             statut);
    printf("\n");
    printf("Temperature range: %.1f°C to %.1f°C\n", temp_min, temp_max);
    printf("Data validation: PASSED\n");
}

/**
 * Affiche un résumé statistique des températures de la journée.
 * Calcule la moyenne, la médiane et l'écart-type.
 *
 * @param donnees  Données météorologiques validées
 */
void cmd_summary(DonneesMeteo *donnees) {
    /* Calculer la moyenne */
    double somme = 0.0;
    for (int i = 0; i < donnees->nb_observations; i++) {
        somme += donnees->observations[i].temperature;
    }
    double moyenne = somme / donnees->nb_observations;

    /* Copier les températures dans un tableau temporaire pour le tri */
    double temperatures[MAX_OBSERVATIONS];
    for (int i = 0; i < donnees->nb_observations; i++) {
        temperatures[i] = donnees->observations[i].temperature;
    }
    qsort(temperatures, donnees->nb_observations, sizeof(double), comparer_doubles);

    /* Calculer la médiane */
    double mediane;
    int    n = donnees->nb_observations;
    if (n % 2 == 1) {
        mediane = temperatures[n / 2];
    } else {
        mediane = (temperatures[n / 2 - 1] + temperatures[n / 2]) / 2.0;
    }

    /* Calculer l'écart-type : σ = sqrt(Σ(xi - μ)² / (n - 1)) */
    double somme_carres = 0.0;
    for (int i = 0; i < n; i++) {
        double ecart = donnees->observations[i].temperature - moyenne;
        somme_carres += ecart * ecart;
    }
    double ecart_type = sqrt(somme_carres / (n - 1));

    /* Déterminer la période couverte */
    int heure_debut = donnees->observations[0].heure;
    int heure_fin   = donnees->observations[n - 1].heure;
    int duree       = heure_fin - heure_debut;

    printf("========================================\n");
    printf("WEATHER SUMMARY\n");
    printf("========================================\n");
    printf("Station: %s (%s)\n", donnees->code_station, donnees->nom_station);
    printf("Province: %s\n",     donnees->province);
    printf("Date: %04d-%02d-%02d (%s)\n",
           donnees->annee, donnees->mois, donnees->jour,
           jour_de_la_semaine(donnees->annee, donnees->mois, donnees->jour));
    printf("Observations: %d\n", n);
    printf("\n");
    printf("Temperature Statistics:\n");
    printf("  Mean:     %.2f°C\n", moyenne);
    printf("  Median:   %.2f°C\n", mediane);
    printf("  Std Dev:   %.2f°C\n", ecart_type);
    printf("\n");
    printf("Period: %02d:00 to %02d:00 (%d hours)\n", heure_debut, heure_fin, duree);
    printf("========================================\n");
}

/**
 * Affiche un rapport détaillé heure par heure avec les changements de température
 * et la tendance générale de la journée.
 *
 * @param donnees  Données météorologiques validées
 */
void cmd_report(DonneesMeteo *donnees) {
    /* En-tête du rapport */
    printf("WEATHER REPORT - %s (%s)\n", donnees->code_station, donnees->nom_station);
    printf("Date: %04d-%02d-%02d (%s)\n",
           donnees->annee, donnees->mois, donnees->jour,
           jour_de_la_semaine(donnees->annee, donnees->mois, donnees->jour));
    printf("\n");

    /* Tableau des observations */
    printf("Time  | Temperature | Change | Status\n");
    printf("------|-------------|--------|----------\n");

    for (int i = 0; i < donnees->nb_observations; i++) {
        int         heure  = donnees->observations[i].heure;
        double      temp   = donnees->observations[i].temperature;
        const char *statut = obtenir_statut_temperature(temp);

        printf("%02d:00 | %7.1f°C  | ", heure, temp);

        if (i == 0) {
            /* Première observation : aucun changement à afficher */
            printf("  ---  ");
        } else {
            double changement = temp - donnees->observations[i - 1].temperature;
            if (changement >= 0) {
                printf(" +%.1f  ", changement);
            } else {
                printf(" %.1f  ", changement);
            }
        }

        printf("| %s\n", statut);
    }

    /* Trouver min et max pour afficher la plage de températures */
    double temp_min = donnees->observations[0].temperature;
    double temp_max = donnees->observations[0].temperature;
    for (int i = 1; i < donnees->nb_observations; i++) {
        if (donnees->observations[i].temperature < temp_min) {
            temp_min = donnees->observations[i].temperature;
        }
        if (donnees->observations[i].temperature > temp_max) {
            temp_max = donnees->observations[i].temperature;
        }
    }

    /* Calculer la tendance à partir de la première et dernière observation */
    double temp_debut = donnees->observations[0].temperature;
    double temp_fin   = donnees->observations[donnees->nb_observations - 1].temperature;
    double difference = temp_fin - temp_debut;

    const char *tendance;
    if (difference > SEUIL_TENDANCE) {
        tendance = "WARMING";
    } else if (difference < -SEUIL_TENDANCE) {
        tendance = "COOLING";
    } else {
        tendance = "STABLE";
    }

    printf("\n");
    printf("Temperature range: %.1f°C to %.1f°C\n", temp_min, temp_max);
    printf("Trend: %s ", tendance);
    if (difference > SEUIL_TENDANCE) {
        printf("(+%.1f°C)\n", difference);
    } else {
        printf("(%.1f°C)\n", difference);
    }
}

/* ============================================================
 * Fonction principale
 * ============================================================ */

/**
 * Point d'entrée du programme.
 * Lit la commande en argument, charge les stations et exécute la commande.
 *
 * @param argc  Nombre d'arguments
 * @param argv  Tableau des arguments
 * @return      0 si succès, 1 si erreur d'utilisation, 2 si erreur de données
 */
int main(int argc, char *argv[]) {
    /* Vérifier qu'une commande a été fournie */
    if (argc < 2) {
        fprintf(stderr, "ERROR: Missing command\n");
        fprintf(stderr, "Usage: weatherstats <command>\n");
        fprintf(stderr, "Available commands: summary, report, range, info, list\n");
        fprintf(stderr, "\n");
        fprintf(stderr, "Try 'weatherstats list' to see available stations.\n");
        return 1;
    }

    const char *commande = argv[1];

    /* Vérifier que la commande est reconnue */
    if (strcmp(commande, "summary") != 0 &&
        strcmp(commande, "report")  != 0 &&
        strcmp(commande, "range")   != 0 &&
        strcmp(commande, "info")    != 0 &&
        strcmp(commande, "list")    != 0) {
        fprintf(stderr, "ERROR: Unknown command '%s'\n", commande);
        fprintf(stderr, "Available commands: summary, report, range, info, list\n");
        return 1;
    }

    /* Charger la base de données des stations */
    Station stations[MAX_STATIONS];
    int     nb_stations = lire_stations(stations, MAX_STATIONS);
    if (nb_stations < 0) {
        fprintf(stderr, "ERROR: Cannot read stations database\n");
        return 2;
    }

    /* La commande list ne nécessite pas de lecture de stdin */
    if (strcmp(commande, "list") == 0) {
        cmd_list(stations, nb_stations);
        return 0;
    }

    /* Lire et valider les données depuis stdin pour les autres commandes */
    DonneesMeteo donnees;
    int          code_retour = lire_et_valider(stations, nb_stations, &donnees);
    if (code_retour != 0) {
        return code_retour;
    }

    /* Exécuter la commande demandée */
    if (strcmp(commande, "range")   == 0) cmd_range(&donnees);
    if (strcmp(commande, "info")    == 0) cmd_info(&donnees);
    if (strcmp(commande, "summary") == 0) cmd_summary(&donnees);
    if (strcmp(commande, "report")  == 0) cmd_report(&donnees);

    return 0;
}
