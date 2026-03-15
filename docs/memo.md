# 🤖 Mémo Projet Rover (ROS 2 / C++)

## 🏗️ Architecture d'un Projet ROS 2 (Colcon)
- `src/` : Contient tous les packages du robot.
  - `rover/` : Notre package principal.
    - `CMakeLists.txt` : Le chef d'orchestre (instructions de compilation).
    - `package.xml` : La carte d'identité du package.
    - `src/` : Les fichiers sources C++ (`.cpp`).
    - `include/rover/` : Les fichiers d'en-tête C++ (`.hpp`).
    - `launch/` : Les scripts de lancement (Python/XML).
    - `urdf/` : Les modèles physiques 3D (XML).

---

## 💻 Concepts C++ & ROS 2

### 1. Le Publisher (L'Émetteur / Le Cerveau)
Envoie des messages sur un canal réseau (Topic).
* **Concept clé :** `create_publisher<type>("topic_name", queue_size)`
* **QoS (Queue Size) :** On met souvent `10` (une file d'attente de 10 messages max) pour éviter l'accumulation de vieux ordres en cas de lag réseau.
* **Timer :** On utilise `create_wall_timer` pour déclencher l'envoi à une fréquence régulière (le temps réel de l'horloge murale).

### 2. Le Subscriber (Le Récepteur / Les Muscles)
Écoute un canal (Topic) et réagit instantanément dès qu'un ordre arrive.
* **Concept clé :** `create_subscription<type>("topic_name", queue_size, callback_function)`
* **Le Callback :** C'est la fonction de réaction. On l'attache au Subscriber grâce à `std::bind(&ClassName::function_name, this, std::placeholders::_1)`.
* **Stockage :** Pour les petits messages de contrôle (comme `geometry_msgs::msg::Twist`), on stocke la donnée par valeur (`velocity_ = msg;`) pour une rapidité d'exécution maximale.

### 3. Les Paramètres (Configuration à chaud)
Permettent de modifier des variables (ex: `default_speed`) pendant que le robot roule, sans jamais recompiler ni redémarrer.
* **Déclaration :** `this->declare_parameter<double>("default_speed", 1.0);`
* **Lecture :** `this->get_parameter("default_speed").as_double();`

### Les Nœuds Standards (Fournis par ROS 2)
Il existe des Nœuds pré-codés par la fondation ROS pour gérer les tâches universelles. On les appelle directement dans nos fichiers de lancement (`launch files`) :
* **`robot_state_publisher`** : Lit le fichier URDF et diffuse le squelette statique du robot sur le réseau.
* **`joint_state_publisher`** : Cherche toutes les articulations non-fixes (`continuous`, etc.) dans l'URDF et publie un angle par défaut (souvent 0) pour éviter que RViz ne cache les pièces mobiles par manque de données.

---

## ⚙️ Les Commandes Indispensables (Terminal)

> ⚠️ **Règle d'or :** Toujours exécuter ces commandes depuis la racine du workspace (`~/Dev/Robotics/RoverProject/`).

### Compilation & Environnement
* `colcon build --packages-select rover` : Compile uniquement notre package.
* `source install/setup.bash` : Charge les modifications. **(À faire impérativement à chaque fois qu'on ouvre un nouveau terminal !)**
* `rm -rf build/rover install/rover` : Vide le cache de compilation si CMake fait des siennes après un oubli de sauvegarde.

### Lancement & Interaction
* `ros2 run rover teleop_node` : Lance un programme individuel manuellement.
* `ros2 launch rover rover_launch.py` : Lance toute l'architecture d'un coup.
* `ros2 param list` : Affiche toutes les variables modifiables du robot.
* `ros2 param set /teleop_node default_speed 0.5` : Modifie la vitesse en direct.

---

## 🧱 Modélisation 3D (URDF)
Le squelette du robot, écrit en XML. Fonctionne comme un assemblage de Lego.
* **`<link>` (Les Os) :** Les parties physiques (châssis, roues). On y définit la forme (`<geometry>`) et l'apparence (`<material>`).
* **`<joint>` (Les Articulations) :** Les liaisons mécaniques (fixes, pivotantes) qui relient les `<link>` entre eux.

### L'Anatomie d'un Fichier URDF (XML)
Le fichier `.urdf` définit la structure physique du robot. Il utilise des coordonnées en mètres et des angles en radians.

* **Le système de coordonnées :**
  * `xyz="X Y Z"` : Position spatiale. X (Avant/Arrière), Y (Gauche/Droite), Z (Haut/Bas).
  * `rpy="R P Y"` : Rotation (Roll, Pitch, Yaw). L'inclinaison sur les 3 axes.
* **`base_footprint` :** Le point d'ancrage standard. Représente la projection 2D du robot sur le sol (son ombre). Indispensable pour la navigation.
* **Balises d'un `<link>` (Composant) :**
  * `<visual>` : L'apparence 3D pour l'humain (RViz).
  * `<collision>` : *(À venir)* La hitbox géométrique pour les calculs physiques.
  * `<inertial>` : *(À venir)* La masse et le centre de gravité.

### L'Arbre Cinématique (Parent / Child)
Dans un fichier URDF, les pièces (`<link>`) sont reliées entre elles par des articulations (`<joint>`) selon une hiérarchie stricte de Parent et d'Enfant.

* **La Règle d'or :** L'Enfant subit toujours les mouvements de son Parent, mais le Parent n'est jamais affecté par les mouvements de son Enfant.
* **L'analogie :** Le torse (Parent) et le bras (Enfant). Si le torse avance, le bras suit. Si le bras se lève, le torse ne bouge pas.
* **Exemple d'un robot :** `base_footprint` (Parent) ➡️ `chassis` (Enfant du footprint / Parent de la roue) ➡️ `roue` (Enfant du châssis).

### Les Joints (Articulations) Avancés
* `type="fixed"` : Soudure. Aucun mouvement possible.
* `type="continuous"` : Rotation infinie (idéal pour les roues de Rover).
* `<axis xyz="X Y Z"/>` : Définit le vecteur autour duquel l'articulation tourne. (ex: `0 1 0` pour tourner autour de l'axe Y).

### Les Géométries
* Boîte : `<box size="X Y Z"/>`
* Cylindre : `<cylinder radius="R" length="L"/>`
  * ⚠️ *Attention :* Les cylindres sont générés verticalement (le long de l'axe Z). Pour faire une roue, il faut ajouter un `rpy="1.5708 0 0"` (rotation de 90° en radians) dans la section `<origin>` du `<visual>`.

### Coordonnées et Repères (Les Origines)
* **Coordonnées Relatives :** Dans un `<joint>`, la balise `<origin>` ne définit pas la position dans le monde absolu, mais le décalage **par rapport au centre géométrique du Parent**.
* Le point `xyz="0 0 0"` d'une articulation est toujours le centre exact de la pièce Parent.

### Les Visuels Multiples (Composite Shapes)
* Un seul `<link>` peut contenir une infinité de balises `<visual>`.
* C'est très utile pour créer des formes complexes (ex: un robot en forme de bonhomme de neige = 1 link + 3 visuels de sphères empilées).
* Tous les `<visual>` d'un même `<link>` sont solidaires. S'ils sont attachés à un joint mobile, toutes les formes tournent ensemble.

## 🧠 Notions C++ Essentielles (Modern C++)

### 1. L'Héritage (Inheritance)
Notre Nœud n'est pas créé de zéro, il hérite de toutes les capacités de base fournies par ROS 2.
* **Syntaxe :** `class TeleopNode : public rclcpp::Node`
* **Constructeur avec initialisation :** `TeleopNode() : Node("teleop_node")` (Appelle le constructeur parent pour donner immédiatement un nom au Nœud lors de sa création).

### 2. Les Pointeurs Intelligents (Smart Pointers)
En C++ moderne, on ne gère plus la mémoire manuellement (fini les `new` et `delete` qui causent des fuites de mémoire). On utilise des pointeurs qui se nettoient tout seuls quand ils ne sont plus utilisés.
* **Création :** `std::make_shared<TeleopNode>()` (Utilisé dans le `main` pour lancer le Nœud de façon sécurisée via `rclcpp::spin`).

### 3. Le mot-clé `auto`
Demande au compilateur de déduire le type de la variable automatiquement, ce qui allège considérablement la lecture du code.
* **Exemple :** `auto message = geometry_msgs::msg::Twist();` (Évite de devoir écrire deux fois le type extrêmement long).

### 4. Les Callbacks et la liaison (`std::bind`)
C'est la technique pour dire à ROS 2 : *"Quand l'événement X se produit, exécute cette fonction précise à l'intérieur de cet objet précis"*.
* **Pour un Timer (sans argument) :** `std::bind(&TeleopNode::send_velocity, this)`
* **Pour un Subscriber (avec argument) :** `std::bind(&MotorControllerNode::receive_velocity, this, std::placeholders::_1)` 
  *(Le `_1` est un espace réservé qui dit "insère le message reçu ici").*

### 5. Les espaces de noms (Namespaces) et Littéraux
Permettent de raccourcir l'écriture du code et d'utiliser des unités de temps naturelles au lieu de compter en millisecondes brutes.
* **Déclaration :** `using namespace std::chrono_literals;`
* **Utilisation :** Permet d'écrire `500ms` ou `1s` directement dans la création du timer.

### 6. Les Logs (L'affichage console)
Pour afficher du texte dans le terminal. C'est beaucoup plus puissant que le classique `std::cout` car cela inclut automatiquement l'heure exacte et le nom du Nœud qui parle.
* **Syntaxe :** `RCLCPP_INFO(this->get_logger(), "Command sent: Move forward at %f m/s", current_speed);`

### 7. Gestion de la Mémoire (Pointeurs Intelligents)
En ROS 2 et C++ moderne, on ne gère pas la mémoire manuellement (pas de `new` / `delete`).

* **`std::unique_ptr` (Le Propriétaire Exclusif) :**
  * Possède la donnée de manière exclusive. Impossible à copier.
  * Utilisation : Le standard par défaut. Idéal pour transférer la propriété (la "patate chaude") sans copier la donnée en mémoire via `std::move()`. C'est ce qui permet le "Zero-Copy" dans ROS 2 pour les gros messages (comme la vidéo).
  
* **`std::shared_ptr` (La Multipropriété) :**
  * Possède un compteur interne. L'objet est détruit de la RAM uniquement quand plus personne ne l'utilise (compteur à 0).
  * Utilisation : **Obligatoire pour l'architecture de base ROS 2** (`Node`, `Publisher`, `Subscription`, `Timer`). 
  * Pourquoi ? Parce que notre code C++ **ET** les moteurs internes de ROS 2 (l'Executor, le Middleware réseau) doivent accéder à ces objets simultanément et en toute sécurité.