# Documentation complète du serveur Zappy

## Vue d'ensemble du projet

Le serveur Zappy est un serveur multijoueur implémenté en C qui simule un monde virtuel où des équipes de joueurs (clients IA) évoluent pour atteindre le niveau 8. Le projet comprend également une interface graphique (GUI) pour observer le jeu en temps réel.

---

## Architecture des fichiers

### 1. `my_server.h` - Fichier d'en-tête principal

Ce fichier contient toutes les définitions de structures, constantes, et prototypes de fonctions du projet.

#### Constantes principales
- `MAX_CLIENTS 100` : Nombre maximum de clients simultanés
- `MAX_TEAMS 10` : Nombre maximum d'équipes
- `MAX_RESOURCES 7` : Nombre de types de ressources
- `TCP_BUFFER_SIZE 1024` : Taille du buffer TCP
- `MAX_PENDING_COMMANDS 10` : Nombre maximum de commandes en attente par client

#### Énumérations

**`orientation_t`** : Directions possibles
- `NORTH = 1, EAST = 2, SOUTH = 3, WEST = 4`

**`resource_t`** : Types de ressources du jeu
- `FOOD = 0` : Nourriture (essentielle pour la survie)
- `LINEMATE = 1` à `THYSTAME = 6` : Pierres précieuses pour les incantations

#### Structures principales

**`tile_s`** : Représente une case du monde
```c
typedef struct tile_s {
    int resources[MAX_RESOURCES];  // Quantité de chaque ressource sur la case
} tile_t;
```

**`command_s`** : Commande en attente d'exécution
```c
typedef struct command_s {
    char *cmd;                    // Nom de la commande
    char *args;                   // Arguments de la commande
    time_t execution_time;        // Moment d'exécution prévu
    struct command_s *next;       // Liste chaînée des commandes
} command_t;
```

**`client_s`** : Représente un client connecté (joueur ou GUI)
```c
typedef struct client_s {
    int fd;                       // Descripteur de fichier socket
    int player_id;                // ID unique du joueur
    int x, y;                     // Position dans le monde
    orientation_t orientation;    // Direction du joueur
    int level;                    // Niveau actuel (1-8)
    int food_units;               // Unités de nourriture possédées
    int resources[MAX_RESOURCES]; // Ressources en inventaire
    time_t last_food_time;        // Dernière consommation de nourriture
    time_t action_end_time;       // Fin d'action en cours
    bool is_authenticated;        // Client authentifié
    bool is_gui;                  // Client GUI ou joueur
    bool is_busy;                 // En cours d'incantation
    char *team_name;              // Nom de l'équipe
    command_t *command_queue;     // File des commandes
    int pending_commands;         // Nombre de commandes en attente
    char tcp_buffer[TCP_BUFFER_SIZE]; // Buffer de réception TCP
    size_t tcp_buffer_len;        // Taille du contenu du buffer
    // Variables pour l'incantation
    int incantation_initiator_x, incantation_initiator_y;
    int incantation_level;
} client_t;
```

**`team_s`** : Représente une équipe
```c
typedef struct team_s {
    char *name;                   // Nom de l'équipe
    int max_clients;              // Nombre maximum de clients
    int connected_clients;        // Clients actuellement connectés
    int available_slots;          // Places disponibles
} team_t;
```

**`server_s`** : Structure principale du serveur
```c
typedef struct server_s {
    int socket_fd;                // Socket d'écoute du serveur
    int port;                     // Port d'écoute
    struct pollfd *fds;           // Descripteurs pour poll()
    int width, height;            // Dimensions du monde
    int freq;                     // Fréquence de jeu
    tile_t **world;               // Grille 2D du monde
    client_t *clients;            // Tableau des clients
    int nb_clients;               // Nombre de clients connectés
    team_t *teams;                // Tableau des équipes
    int nb_teams;                 // Nombre d'équipes
    bool game_running;            // État du jeu
    int next_player_id;           // Prochain ID de joueur
    time_t start_time;            // Heure de démarrage du serveur
} server_t;
```

---

### 2. `main.c` - Point d'entrée du programme

#### `void print_usage(void)`
Affiche l'aide d'utilisation du programme avec tous les paramètres requis.

#### `int parse_teams(char **av, int start, int end, char ***team_names, int *nb_teams)`
**Paramètres :**
- `av` : Arguments de ligne de commande
- `start` : Index de début des noms d'équipes
- `end` : Index de fin des noms d'équipes
- `team_names` : Pointeur vers le tableau de noms d'équipes (sortie)
- `nb_teams` : Pointeur vers le nombre d'équipes (sortie)

**Fonctionnalité :** Parse les noms d'équipes à partir des arguments de ligne de commande et alloue la mémoire nécessaire.

**Valeur de retour :** 0 en cas de succès, 84 en cas d'erreur.

#### `int parse_args(int ac, char **av, int *port, int *width, int *height, char ***team_names, int *nb_teams, int *clients_per_team, int *freq)`
**Paramètres :**
- `ac, av` : Arguments de ligne de commande
- Tous les autres paramètres sont des pointeurs vers les variables à remplir

**Fonctionnalité :** Parse tous les arguments de ligne de commande du serveur :
- `-p port` : Port d'écoute
- `-x width` : Largeur du monde
- `-y height` : Hauteur du monde
- `-n name1 name2 ...` : Noms des équipes
- `-c clientsNb` : Nombre de clients par équipe
- `-f freq` : Fréquence du jeu

**Validations effectuées :**
- Port entre 1 et 65535
- Dimensions positives
- Au moins une équipe
- Nombre de clients positif
- Fréquence positive

#### `void cleanup_args(char **team_names, int nb_teams)`
Libère la mémoire allouée pour les noms d'équipes.

#### `int main(int ac, char **av)`
Point d'entrée principal qui :
1. Parse les arguments
2. Affiche les paramètres de configuration
3. Initialise le serveur
4. Lance la boucle principale
5. Nettoie les ressources

---

### 3. `server_setup.c` - Initialisation du serveur

#### Constantes de densité des ressources
```c
static const double RESOURCE_DENSITY[MAX_RESOURCES] = {
    0.5, // FOOD - 50% de la taille de la carte
    0.3, // LINEMATE - 30%
    0.15,// DERAUMERE - 15%
    0.1, // SIBUR - 10%
    0.1, // MENDIANE - 10%
    0.08,// PHIRAS - 8%
    0.05 // THYSTAME - 5%
};
```

#### `void init_world(server_t *server)`
**Fonctionnalité :** Initialise la grille 2D du monde en allouant la mémoire et en appelant `spawn_resources()`.

**Processus :**
1. Alloue un tableau de pointeurs pour les lignes
2. Alloue chaque ligne individuellement
3. Initialise toutes les cases à zéro
4. Génère les ressources initiales

#### `void spawn_resources(server_t *server)`
**Fonctionnalité :** Génère aléatoirement des ressources sur la carte selon les densités prédéfinies.

**Algorithme :**
1. Pour chaque type de ressource
2. Calcule la quantité basée sur la taille de la carte et la densité
3. Place aléatoirement chaque unité sur une case

#### `int init_teams(server_t *server, char **team_names, int nb_teams, int clients_per_team)`
**Fonctionnalité :** Initialise toutes les équipes avec leurs paramètres.

**Pour chaque équipe :**
- Duplique le nom
- Définit le nombre maximum de clients
- Initialise les compteurs à zéro

#### `int create_socket(int port)`
**Fonctionnalité :** Crée et configure le socket d'écoute du serveur.

**Étapes :**
1. Crée un socket TCP
2. Active SO_REUSEADDR pour éviter "Address already in use"
3. Lie le socket au port spécifié
4. Met le socket en mode écoute

**Valeur de retour :** Descripteur de fichier du socket ou -1 en cas d'erreur.

#### `int setup_server(server_t *server, int port, int width, int height, char **team_names, int nb_teams, int clients_per_team, int freq)`
**Fonctionnalité :** Fonction principale d'initialisation qui orchestre toute la configuration du serveur.

**Processus complet :**
1. Initialise la structure serveur à zéro
2. Définit tous les paramètres de base
3. Crée le socket d'écoute
4. Initialise les équipes
5. Initialise le générateur aléatoire
6. Crée le monde et génère les ressources
7. Alloue la mémoire pour les clients
8. Configure le système de polling
9. Affiche un message de confirmation

#### `tile_t *get_tile(server_t *server, int x, int y)`
**Fonctionnalité :** Récupère une case du monde en gérant le wrapping (monde circulaire).

**Gestion du wrapping :**
- Les coordonnées négatives sont converties en coordonnées positives équivalentes
- Les coordonnées dépassant les limites sont ramenées dans les limites

#### `void normalize_coordinates(server_t *server, int *x, int *y)`
**Fonctionnalité :** Normalise les coordonnées pour gérer le monde circulaire.

#### `bool is_valid_position(server_t *server, int x, int y)`
**Fonctionnalité :** Vérifie si des coordonnées sont dans les limites du monde (avant normalisation).

---

### 4. `server_loop.c` - Boucle principale du serveur

#### `void run_server(server_t *server)`
**Fonctionnalité :** Boucle principale du serveur qui gère tous les événements.

**Cycle de traitement :**
1. **Poll des sockets** avec timeout de 1 seconde
2. **Nouvelles connexions** si le socket d'écoute est prêt
3. **Messages clients** pour chaque socket prêt
4. **Exécution des commandes** en attente
5. **Mise à jour de l'état** du jeu

#### `void handle_new_connection(server_t *server)`
**Fonctionnalité :** Gère l'arrivée d'un nouveau client.

**Processus :**
1. Accepte la connexion
2. Vérifie la limite de clients
3. Initialise la structure client :
   - Position aléatoire
   - Orientation aléatoire
   - Niveau 1
   - 10 unités de nourriture
   - Inventaire vide
4. Ajoute le client aux structures de polling
5. Envoie le message de bienvenue "WELCOME\n"

#### `void handle_client_request(server_t *server, int client_index)`
**Fonctionnalité :** Traite les données reçues d'un client.

**Gestion du protocole TCP :**
1. Lit les données dans un buffer temporaire
2. Ajoute au buffer de réception du client
3. Traite ligne par ligne (délimiteur '\n')
4. Supprime les '\r' si présents
5. Appelle `process_command()` pour chaque ligne complète
6. Conserve les données partielles pour la prochaine réception

**Gestion des déconnexions :**
- Détecte les déconnexions (recv retourne 0 ou -1)
- Appelle `remove_client()` pour nettoyer

#### `void remove_client(server_t *server, int client_index)`
**Fonctionnalité :** Supprime proprement un client déconnecté.

**Nettoyage complet :**
1. **File de commandes** : Libère toutes les commandes en attente
2. **Notifications GUI** : Informe les interfaces graphiques de la mort du joueur
3. **Équipes** : Met à jour les compteurs d'équipe
4. **Mémoire** : Libère le nom d'équipe
5. **Socket** : Ferme la connexion
6. **Tableaux** : Décale tous les clients suivants
7. **Polling** : Met à jour les structures de poll

#### `void execute_pending_commands(server_t *server)`
**Fonctionnalité :** Exécute les commandes dont le temps d'exécution est arrivé.

**Gestion des incantations :**
- Vérifie si des incantations se terminent
- Rassemble tous les participants
- Appelle `complete_incantation()`

**Exécution des commandes normales :**
1. Vérifie si le client n'est pas occupé
2. Vérifie si le temps d'exécution est atteint
3. Retire la commande de la file
4. Exécute la commande appropriée
5. Libère la mémoire de la commande

**Commandes supportées :**
- Mouvement : Forward, Right, Left
- Information : Look, Inventory, Connect_nbr
- Interaction : Take, Set, Broadcast, Eject
- Spéciales : Fork, Incantation

#### `void update_game_state(server_t *server)`
**Fonctionnalité :** Met à jour l'état global du jeu selon la fréquence.

**Gestion de la faim :**
- Intervalle : 126 / freq secondes
- Chaque joueur consomme 1 unité de nourriture
- Mort si plus de nourriture

**Génération de ressources :**
- Intervalle : 20 / freq secondes
- Appelle `spawn_resources()`
- Notifie les GUI toutes les 5 générations

---

### 5. `client_command.c` - Commandes des joueurs

#### `void process_command(server_t *server, client_t *client, char *command)`
**Fonctionnalité :** Point d'entrée pour toutes les commandes des clients.

**Logique de routage :**
1. **Non authentifié** → `authenticate_client()`
2. **Client GUI** → `process_gui_command()`
3. **File pleine** → Ignore la commande
4. **Commande valide** → Ajoute à la file avec le bon timing

**Temps d'exécution par commande :**
- **Instantané (0)** : Look, Inventory, Connect_nbr
- **Rapide (7)** : Forward, Right, Left, Take, Set, Broadcast, Eject
- **Lent (42)** : Fork
- **Très lent (300)** : Incantation

#### `void cmd_look(server_t *server, client_t *client)`
**Fonctionnalité :** Implémente la commande "Look" qui retourne la vision du joueur.

**Algorithme de vision :**
1. **Portée** : Égale au niveau du joueur
2. **Parcours par distance** : De 0 à la portée
3. **Parcours par offset** : De -distance à +distance
4. **Orientation** : Détermine la direction de base
5. **Contenu** : Joueurs puis ressources

**Format de sortie :** `[case0,case1,case2,...]`

**Exemple de vision niveau 2 :**
```
Distance 0: [case actuelle]
Distance 1: [gauche,avant,droite]
Distance 2: [loin_gauche,loin_avant_gauche,loin_avant,loin_avant_droite,loin_droite]
```

#### `void cmd_inventory(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne l'inventaire complet du joueur.

**Format :** `[food X, linemate Y, deraumere Z, ...]`

#### `void cmd_connect_nbr(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne le nombre de places disponibles dans l'équipe du joueur.

#### `void cmd_forward(server_t *server, client_t *client)`
**Fonctionnalité :** Fait avancer le joueur d'une case dans sa direction.

**Calcul de la nouvelle position :**
- NORTH : y--
- EAST : x++
- SOUTH : y++
- WEST : x--

**Post-traitement :**
- Normalise les coordonnées
- Envoie "ok"
- Notifie les GUI du mouvement

#### `void cmd_right(server_t *server, client_t *client)`
**Fonctionnalité :** Fait tourner le joueur de 90° vers la droite.

**Rotation :** `orientation = (orientation % 4) + 1`

#### `void cmd_left(server_t *server, client_t *client)`
**Fonctionnalité :** Fait tourner le joueur de 90° vers la gauche.

**Rotation :** `orientation = orientation - 1` (avec gestion du wraparound)

#### `void cmd_broadcast(server_t *server, client_t *client, char *message)`
**Fonctionnalité :** Diffuse un message à tous les joueurs avec calcul de direction.

**Processus :**
1. Vérifie que le message n'est pas vide
2. Pour chaque joueur authentifié (sauf expéditeur et GUI)
3. Calcule la direction du son avec `calculate_sound_direction()`
4. Envoie `message X,message` où X est la direction
5. Notifie les GUI

#### `void cmd_fork(server_t *server, client_t *client)`
**Fonctionnalité :** Crée un nouvel œuf (place disponible) pour l'équipe.

**Effet :** Incrémente `available_slots` de l'équipe du joueur.

#### `void cmd_eject(server_t *server, client_t *client)`
**Fonctionnalité :** Éjecte tous les autres joueurs de la case actuelle.

**Processus :**
1. Trouve tous les joueurs sur la même case
2. Les déplace d'une case dans la direction du joueur
3. Leur envoie `eject: X` où X est la direction
4. Notifie les GUI
5. Retourne "ok" si au moins un joueur éjecté, "ko" sinon

#### `void cmd_take(server_t *server, client_t *client, char *object)`
**Fonctionnalité :** Ramasse une ressource de la case actuelle.

**Vérifications :**
1. Ressource valide
2. Ressource présente sur la case

**Gestion spéciale pour la nourriture :**
- Nourriture → `food_units`
- Autres ressources → `resources[type]`

#### `void cmd_set(server_t *server, client_t *client, char *object)`
**Fonctionnalité :** Dépose une ressource sur la case actuelle.

**Inverse de cmd_take :**
- Vérifie que le joueur possède la ressource
- Transfère de l'inventaire vers la case

#### `void cmd_incantation(server_t *server, client_t *client)`
**Fonctionnalité :** Lance une tentative d'incantation.

**Délègue à :** `start_incantation(server, client)`

---

### 6. `gui_command.c` - Commandes de l'interface graphique

#### `void gui_msz(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne les dimensions du monde.

**Format :** `msz X Y` où X est la largeur et Y la hauteur.

#### `void gui_bct(server_t *server, client_t *client, int x, int y)`
**Fonctionnalité :** Retourne le contenu d'une case spécifique.

**Vérifications :** Coordonnées dans les limites du monde.

**Format :** `bct X Y food linemate deraumere sibur mendiane phiras thystame`

**Erreur :** Envoie "sbp" si coordonnées invalides.

#### `void gui_mct(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne le contenu de toutes les cases du monde.

**Implémentation :** Appelle `gui_bct()` pour chaque case.

#### `void gui_tna(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne les noms de toutes les équipes.

**Format :** `tna TEAM_NAME` (une ligne par équipe).

#### `void gui_ppo(server_t *server, client_t *client, int player_id)`
**Fonctionnalité :** Retourne la position et l'orientation d'un joueur.

**Format :** `ppo #ID X Y ORIENTATION`

**Erreur :** "sbp" si joueur inexistant.

#### `void gui_plv(server_t *server, client_t *client, int player_id)`
**Fonctionnalité :** Retourne le niveau d'un joueur.

**Format :** `plv #ID LEVEL`

#### `void gui_pin(server_t *server, client_t *client, int player_id)`
**Fonctionnalité :** Retourne l'inventaire complet d'un joueur.

**Format :** `pin #ID X Y food linemate deraumere sibur mendiane phiras thystame`

#### `void gui_sgt(server_t *server, client_t *client)`
**Fonctionnalité :** Retourne la fréquence actuelle du serveur.

**Format :** `sgt FREQ`

#### `void gui_sst(server_t *server, client_t *client, int new_freq)`
**Fonctionnalité :** Modifie la fréquence du serveur.

**Validation :** Fréquence > 0

**Format :** `sst NEW_FREQ` en cas de succès.

#### `void process_gui_command(server_t *server, client_t *client, char *command)`
**Fonctionnalité :** Router principal pour toutes les commandes GUI.

**Commandes supportées :**
- `msz` : Dimensions du monde
- `bct X Y` : Contenu d'une case
- `mct` : Contenu de toutes les cases
- `tna` : Noms des équipes
- `ppo ID` : Position d'un joueur
- `plv ID` : Niveau d'un joueur
- `pin ID` : Inventaire d'un joueur
- `sgt` : Fréquence actuelle
- `sst FREQ` : Nouvelle fréquence

**Erreurs :**
- "sbp" : Mauvais paramètres
- "suc" : Commande inconnue

---

### 7. `incantation.c` - Système d'incantation

#### Tableau des prérequis d'incantation
```c
static const int INCANTATION_REQUIREMENTS[8][8] = {
    // {niveau_cible, nb_joueurs, linemate, deraumere, sibur, mendiane, phiras, thystame}
    {1, 1, 1, 0, 0, 0, 0, 0},  // Niveau 1→2
    {2, 2, 1, 1, 1, 0, 0, 0},  // Niveau 2→3
    {3, 2, 2, 0, 1, 0, 2, 0},  // Niveau 3→4
    {4, 4, 1, 1, 2, 0, 1, 0},  // Niveau 4→5
    {5, 4, 1, 2, 1, 3, 0, 0},  // Niveau 5→6
    {6, 6, 1, 2, 3, 0, 1, 0},  // Niveau 6→7
    {7, 6, 2, 2, 2, 2, 2, 1},  // Niveau 7→8
    {8, 0, 0, 0, 0, 0, 0, 0}   // Niveau 8 (max)
};
```

#### `bool check_incantation_requirements(server_t *server, client_t *client, client_t **participants, int *num_participants)`
**Fonctionnalité :** Vérifie si une incantation peut avoir lieu.

**Vérifications :**
1. **Niveau maximum** : Le joueur n'est pas déjà niveau 8
2. **Participants requis** : Compte les joueurs du même niveau sur la même case
3. **Ressources sur la case** : Vérifie toutes les ressources nécessaires

**Critères pour être participant :**
- Même position (x, y)
- Même niveau
- Non-GUI
- Authentifié
- Non occupé par une autre action

#### `void start_incantation(server_t *server, client_t *client)`
**Fonctionnalité :** Démarre le processus d'incantation.

**Processus :**
1. Vérifie les prérequis avec `check_incantation_requirements()`
2. Si échec : envoie "ko"
3. Si succès :
   - Calcule le temps de fin : `now + (300 / freq)`
   - Marque tous les participants comme occupés
   - Enregistre les paramètres d'incantation
   - Envoie le message de début à tous les participants
   - Notifie les GUI du début d'incantation

#### `void complete_incantation(server_t *server, client_t **participants, int num_participants)`
**Fonctionnalité :** Termine une incantation et applique ses effets.

**Validation finale :**
1. Vérifie que les participants sont toujours valides
2. Qu'ils sont toujours sur la bonne case
3. Qu'ils ont toujours le bon niveau
4. Révérifie les prérequis

**En cas de succès :**
1. **Consomme les ressources** de la case selon les prérequis
2. **Augmente le niveau** de tous les participants valides
3. **Libère les participants** (is_busy = false)
4. **Envoie confirmation** à chaque participant
5. **Notifie les GUI** de la fin et des changements de niveau
6. **Met à jour l'affichage** de la case
7. **Vérifie la condition de victoire**

**En cas d'échec :**
- Envoie "ko" à tous les participants
- Libère tous les participants
- Notifie les GUI de l'échec

#### `void check_win_condition(server_t *server)`
**Fonctionnalité :** Vérifie si une équipe a gagné.

**Condition de victoire :** 6 joueurs de niveau 8 dans la même équipe.

**Processus :**
1. Pour chaque équipe
2. Compte les joueurs authentifiés de niveau ≥ 8
3. Si ≥ 6 joueurs :
   - Arrête le jeu (`game_running = false`)
   - Envoie `seg TEAM_NAME` aux GUI
   - Affiche le message de victoire

---

### 8. `get_notifications.c` - Notifications GUI

Toutes les fonctions de ce fichier suivent le même pattern :
1. Parcourent tous les clients connectés
2. Filtrent les clients GUI authentifiés
3. Envoient le message approprié

#### `void notify_gui_player_connection(server_t *server, client_t *client)`
**Message :** `pnw #ID X Y ORIENTATION LEVEL TEAM_NAME`

**Utilisation :** Quand un joueur rejoint une équipe.

#### `void notify_gui_player_movement(server_t *server, client_t *client)`
**Message :** `ppo #ID X Y ORIENTATION`

**Utilisation :** Après chaque mouvement ou rotation.

#### `void notify_gui_player_death(server_t *server, int player_id)`
**Message :** `pdi #ID`

**Utilisation :** Quand un joueur meurt ou se déconnecte.

#### `void notify_gui_resource_drop(server_t *server, client_t *client, resource_t resource)`
**Message :** `pdr #ID RESOURCE_ID`

**Utilisation :** Quand un joueur dépose une ressource.

#### `void notify_gui_resource_collect(server_t *server, client_t *client, resource_t resource)`
**Message :** `pgt #ID RESOURCE_ID`

**Utilisation :** Quand un joueur ramasse une ressource.

#### `void notify_gui_broadcast(server_t *server, client_t *client, char *message)`
**Message :** `pbc #ID MESSAGE`

**Utilisation :** Quand un joueur diffuse un message.

#### `void notify_gui_expulsion(server_t *server, int player_id)`
**Message :** `pex #ID`

**Utilisation :** Quand un joueur est éjecté.

#### `void notify_gui_fork(server_t *server, client_t *client)`
**Message :** `pfk #ID`

**Utilisation :** Quand un joueur exécute Fork.

#### `void notify_gui_tile_content(server_t *server, int x, int y)`
**Message :** `bct X Y food linemate deraumere sibur mendiane phiras thystame`

**Utilisation :** Quand le contenu d'une case change.

#### `void notify_gui_incantation_start(server_t *server, int x, int y, int level, client_t **participants, int num_participants)`
**Message :** `pic X Y LEVEL #ID1 #ID2 #ID3 ...`

**Utilisation :** Au début d'une incantation, liste tous les participants.

#### `void notify_gui_incantation_end(server_t *server, int x, int y, int result)`
**Message :** `pie X Y RESULT`

**Paramètres :**
- `result` : 1 pour succès, 0 pour échec

**Utilisation :** À la fin d'une incantation.

#### `void notify_gui_level_change(server_t *server, client_t *client)`
**Message :** `plv #ID NEW_LEVEL`

**Utilisation :** Quand un joueur monte de niveau après une incantation.

#### `void notify_gui_egg_laid(server_t *server, int egg_id, int player_id, int x, int y)`
**Message :** `enw #EGG_ID #PLAYER_ID X Y`

**Utilisation :** Quand un œuf est pondu (actuellement non utilisé dans ce code).

#### `void notify_gui_egg_hatched(server_t *server, int egg_id)`
**Message :** `eht #EGG_ID`

**Utilisation :** Quand un œuf éclot (actuellement non utilisé).

#### `void notify_gui_egg_died(server_t *server, int egg_id)`
**Message :** `edi #EGG_ID`

**Utilisation :** Quand un œuf meurt (actuellement non utilisé).

---

### 9. `server_utils.c` - Fonctions utilitaires

#### `void authenticate_client(server_t *server, client_t *client, char *team_name)`
**Fonctionnalité :** Authentifie un client comme joueur ou GUI.

**Processus pour GUI (`team_name == "GRAPHIC"`) :**
1. Marque le client comme GUI
2. Définit le nom d'équipe à "GRAPHIC"
3. Envoie l'état initial complet :
   - Dimensions du monde (`msz`)
   - Fréquence actuelle (`sgt`)
   - Contenu de toutes les cases (`mct`)
   - Noms des équipes (`tna`)
   - Informations de tous les joueurs connectés (`pnw`)

**Processus pour joueur :**
1. Vérifie que l'équipe existe
2. Vérifie qu'il reste des places disponibles
3. Met à jour les compteurs d'équipe
4. Envoie les informations de connexion :
   - Nombre de places restantes
   - Dimensions du monde
5. Notifie les GUI de la nouvelle connexion

#### `void send_response(client_t *client, const char *response)`
**Fonctionnalité :** Envoie une réponse à un client de manière sécurisée.

**Gestion d'erreurs :**
- Vérifie que le socket est valide
- Utilise `MSG_NOSIGNAL` pour éviter SIGPIPE
- Ignore les erreurs EPIPE et ECONNRESET (connexions fermées)

#### `void add_command_to_queue(client_t *client, char *cmd, char *args, int execution_time)`
**Fonctionnalité :** Ajoute une commande à la file d'attente d'un client.

**Structure de la commande :**
- Duplique le nom et les arguments
- Calcule le temps d'exécution : `maintenant + (temps_base / 100.0)`
- Ajoute à la fin de la liste chaînée

**Gestion de la file :**
- Les commandes sont exécutées dans l'ordre FIFO
- Le temps d'exécution dépend de la fréquence du serveur

#### `resource_t string_to_resource(const char *str)`
**Fonctionnalité :** Convertit une chaîne en type de ressource.

**Correspondances :**
- "food" → FOOD
- "linemate" → LINEMATE
- "deraumere" → DERAUMERE
- "sibur" → SIBUR
- "mendiane" → MENDIANE
- "phiras" → PHIRAS
- "thystame" → THYSTAME
- Autres → MAX_RESOURCES (erreur)

#### `const char *resource_to_string(resource_t resource)`
**Fonctionnalité :** Convertit un type de ressource en chaîne.

**Inverse de la fonction précédente.**

#### `int get_vision_range(int level)`
**Fonctionnalité :** Calcule la portée de vision d'un joueur.

**Formule :** `portée = niveau`

**Exemple :**
- Niveau 1 : voit 0-1 cases
- Niveau 2 : voit 0-2 cases
- Niveau 8 : voit 0-8 cases

#### `int calculate_sound_direction(server_t *server, client_t *sender, client_t *receiver)`
**Fonctionnalité :** Calcule la direction d'un son pour un joueur.

**Algorithme complexe :**
1. **Calcul des distances** avec gestion du monde circulaire
2. **Choix du chemin le plus court** grâce au wrapping
3. **Calcul de l'angle** avec `atan2()`
4. **Compensation de l'orientation** du receveur
5. **Normalisation** entre 0 et 2π
6. **Conversion** en direction 1-8

**Directions :**
```
  8  1  2
  7  0  3
  6  5  4
```

**Cas spéciaux :**
- Même position → direction 0
- Gestion du monde circulaire pour les distances

---

### 10. `Makefile` - Compilation

#### Variables principales
- `SRC_LIB` : Fichiers sources de la bibliothèque
- `SRC_MAIN` : Fichier source principal (main.c)
- `INC_DIR` : Répertoire des headers
- `CFLAGS` : Options de compilation avec standards C99 et POSIX
- `LDFLAGS` : Liaison avec la bibliothèque mathématique

#### Cibles principales

**`all`** : Compile le projet complet
- Dépend de `$(NAME)` (zappy_server)

**`$(NAME)`** : Exécutable principal
- Compile main.c
- Lie avec la bibliothèque libmy.a
- Ajoute les flags mathématiques

**`$(LIB_NAME)`** : Bibliothèque statique
- Compile tous les fichiers sources
- Crée l'archive avec `ar rc`

**`clean`** : Supprime les fichiers objets

**`fclean`** : Supprime tout (objets + exécutables + bibliothèque)

**`re`** : Recompilation complète (fclean + all)

**`debug`** : Version debug avec sanitizers
- Ajoute `-fsanitize=address` et `-fsanitize=undefined`
- Ajoute `-DDEBUG` pour les traces de débogage

---

## Flux d'exécution détaillé

### 1. Démarrage du serveur

1. **Parsing des arguments** (`main.c`)
   - Validation de tous les paramètres
   - Allocation des noms d'équipes

2. **Initialisation** (`server_setup.c`)
   - Création du socket d'écoute
   - Allocation de la mémoire pour le monde
   - Génération des ressources initiales
   - Configuration des équipes
   - Préparation des structures de polling

3. **Lancement de la boucle** (`server_loop.c`)
   - Le serveur entre dans `run_server()`
   - Polling continu des sockets

### 2. Connexion d'un client

1. **Détection** : Poll détecte une nouvelle connexion
2. **Acceptation** : `handle_new_connection()` accepte le socket
3. **Initialisation** : Création de la structure client
4. **Message de bienvenue** : "WELCOME\n"
5. **Attente d'authentification** : Le client doit envoyer un nom d'équipe

### 3. Authentification

1. **Réception du nom** : `handle_client_request()` reçoit le nom d'équipe
2. **Validation** : `authenticate_client()` vérifie l'équipe et les places
3. **Configuration** :
   - Joueur : Rejoint l'équipe, reçoit les infos de monde
   - GUI : Reçoit l'état complet du jeu

### 4. Exécution des commandes

1. **Réception** : `handle_client_request()` parse les lignes
2. **Ajout à la file** : `process_command()` ajoute avec timing
3. **Exécution différée** : `execute_pending_commands()` exécute au bon moment
4. **Notifications** : Les GUI sont informées de tous les changements

### 5. Cycle de vie du jeu

1. **Consommation de nourriture** : Toutes les 126/freq secondes
2. **Génération de ressources** : Toutes les 20/freq secondes
3. **Incantations** : Processus complexe de 300/freq secondes
4. **Condition de victoire** : Vérifiée après chaque incantation réussie

---

## Points techniques importants

### Gestion de la mémoire
- Allocation dynamique pour les équipes, le monde, et les clients
- Libération systématique lors des déconnexions
- Nettoyage complet à l'arrêt du serveur

### Protocole réseau
- TCP avec buffering pour gérer les messages partiels
- Parsing ligne par ligne avec support '\r\n' et '\n'
- Gestion robuste des déconnexions

### Synchronisation temporelle
- Tous les timings basés sur la fréquence du serveur
- File de commandes avec exécution différée
- Gestion des actions longues (incantations)

### Architecture modulaire
- Séparation claire entre les commandes joueurs et GUI
- Système de notifications découplé
- Fonctions utilitaires réutilisables

### Monde circulaire
- Coordonnées wrappées automatiquement
- Calculs de distance optimisés pour le chemin le plus court
- Gestion cohérente dans toutes les fonctions

Cette architecture permet une extensibilité facile et une maintenance simplifiée du code.