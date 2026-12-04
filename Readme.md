# Oscour

Système d'exploitation x86 développé dans un but éducatif sur deux ans (entre mes 15 et 17 ans) pour comprendre le fonctionnement bas niveau d'un ordinateur.

![demo](Gif/presentation.gif)

## Vue d'ensemble

OScour est un mini-noyau écrit en C (avec quelques instructions `asm` inline). Il :

1. démarre depuis un bootloader ;
2. affiche une bannière ASCII ;
3. lit la carte mémoire du BIOS (e820) et installe une heap avec un allocateur maison ;
4. lance un shell (ring 0) interactif (`root@local:`) piloté au clavier par *polling*.

| Aspect | Choix dans le code |
|---|---|
| Mode CPU | Protégé 32 bits, ring 0 uniquement |
| Interruptions | KERNEL PANIC uniquement |
| Multitâche | Non (Pour le moment) |
| Protection mémoire | Détection de corruption uniquement |
| Écran | Mode texte VGA, mémoire vidéo en `0xB8000` |
| Disque | ATA PIO, LBA 28 bits, FAT, canal primaire (ports `0x1F0`–`0x1F7`) |
| Bibliothèque standard | Aucune : `strlen`, `memset`, `itoa`, `allocate`, `free`… sont réécrits |

### Flux de démarrage

```
Bootloader   							  (boot.asm)
  ├─ lit la carte mémoire BIOS (e820) → 0x8000 (compteur) / 0x8004 (entrées)
  ├─ écrit le nombre de secteurs du kernel → 0x500
  ├─ charge le kernel en RAM (à 0x1000) et saute à _start
  ▼
_start()                                  (main.c)
  1. load_art()          affiche la bannière
  2. init_entry()        Interruptions
  3. init_memory_info()  e820 → heap_start / heap_max / actual_adr ; affiche secteurs et stack
  3. put_fonctions()     FUNCTIONS_TABLE[0] = kprint
  4. shell_loop()        boucle infinie, ne retourne jamais
```

### Valeurs écrites en mémoire (brut)

| Fichier | utilisation |
|---|---|
| Bootloader | Écrit un `int` (nombre de secteurs du kernel) en `0x500`, le compteur e820 (`uint16_t`) en `0x8000` et les entrées de 24 octets à partir de `0x8004` |
| kernel | Table des fonctions en `0x504` permet de retrouver facilement une fonction |

## Fonctionnalités
- Bootloader 16 bits
- Passage en protected mode
- GDT
- Kernel en C
- Affichage VGA 80x25
- Gestion clavier via scancodes
- Allocation mémoire basique
- Système de commandes
- Chargement du kernel depuis le disque
- Gestion de programmes externes

## Technologies
- x86 Assembly
- x86 Machine Code
- C
- NASM
- GCC
- QEMU
- MAKEFILE

## Compilation
`make` tout compiler et démarrer <br>
`make programs` compiler uniquement le programme externe <br>
`make link` link l'os <br>
`make k_binary` passer de l *elf* en *bin* <br>
`make clean` supprimer les fichiers de compilations <br>
Compilation avec `make compile` et démarrage avec `make run` ou `make` pou

## Chronologie
Ce projet a débuté il y a un moment, en 2024 quand j'avais 15 ans, ce projet à d'abord été un moyen d'apprendre l'assembleur et les systèmes qui font fonctionner un ordinateur. La branche principal est **main**, il y a bien d'autres branches mais elles ne sont plus utilisé depuis les refactos de code.
En 2024 je crée la première version qui se base grandement sur de l'IA et pas beaucoup sur mes connaissances personnelles. Je suis resté longtemps bloqué sur des bugs qui étaient lié à des manques de connaissance comme par exemple le nombre de secteurs lu bloqué à deux. J'ai suivi des tutoriels simple pour permettre de créer un bootloader qui boot sur un kernel basique mais en étant bloqué à 2 secteurs lu.
(1 secteur = 512 octets)
Le projet n'est pas allé plus loin qu'un simple bootloader bien trop complexe qui boot sur un kernel très minimaliste avec uniquement la possibilité d'écrire quelques caractères à l'écran. Puis plus tard en 2025 je reprend le projet en voulant le recoder en apprenant réellement. Je repars d'une base saine et commence à apprendre le fonctionnement d'un bootloader, d'une table **GDT**, des **rings** . J'apprend notament comment lire depuis le disque avec **CHS** et je tien un carnet de notes avec des compétences acquise. J'essaye d'utiliser l'IA un minimum et de m'appuyer sur 
[OsDev](https://wiki.osdev.org/Expanded_Main_Page). Malheuresement je reste bloqué sur des bugs qui me semblent illogique (encore l'erreur des secteurs) j'abandonne donc le projet.
2026 je réouvre le projet avec maintenant une meilleure connaissance du C et de l'assembleur et je remarque en relisant le code que seulement deux secteurs sont lu ce qui cause des problèmes. Je décide de repartir sur le projet avec uniquement mon ancien bootloader qui fonctionne très bien et que j'ai par la suite amélioré.

## Rapport à l'IA
J'ai voulu approfondir mes connaissances avec l'aide de l'ia sans être dépendant, elle me sert uniquement à apprendre et pas à écrire du code bêtement. Je voulais vraiment comprendre par moi même le code.
Alors chaque ligne de code est comprise et je comprend absolument tout le code même si des parties sont assistés avec de l'ia c'est uniquement pour comprendre des concepts.

# Programme

## Le bootloader
Le bootloader est la partie la plus vielle et la plus commenté du code, elle a été réalisé à partir de tutoriels pour apprendre à coder en assembleur puis modifié et adapté à mes besoins. Dernièrement j'ai copié collé un morceau de code de [OsDev](https://wiki.osdev.org/Expanded_Main_Page) pour récupérer des informations sur la ram disponible et autres informations systèmes.
Le bootloader est codé en assembleur. Chaque étape du boot est documenté dans le code, de l'initialisation des registres et de l'offset au jump kernel en passant par la tables GDT. 
La table GDT est l'unique partie du bootloader que je ne maîtrise pas encore car c'est une partie qui donne les autorisations nécessaire au fonctionnement de l'OS.
Tout le code vient de moi  sauf la partie pour récupérer les infos de la ram qui a été fait avec le site OSDev.
Le bootloader fait exactement 512 octets ce qui est nécessaire pour booter, il doit se finir par `55 AA`.

## Le kernel
Je ne vais pas revenir sur chaque fichiers et fonctions du kernel mais il fonctionne ainsi:<br>
Le kernel.c est le fichier qui est executé en premier, la fonction `_start()` est la fonction d'entrée du code et est placé à *0x1000* soit à 1 Ko.<br> Tout le kernel est chargé dans la ram à cet endroit, la stack est placé dans l autre sens et grandit vers les adresses basse, vers le kernel dans la ram. Son pointeur est placé à ***0x80000***, le kernel fini actuellement à ***0x300E***, donc en stack on a ***0x80000 - 0x300E*** (à l'heure actuelle ça depend de la taille du kernel), ce qui laisse ***0x7CFF2*** octets libre d'espace stack soit 511986 Octets de stack.<br>
Le kernel gère les Inputs / Outputs avec un affichage en VGA *(80x25)*, les inputs sont gérés avec les scancodes, et permettent de remplir un buffer de 256 octets, ce buffer est donné à un fichier d'execution de commandes quand la touche ***Entrée*** est pressée, ce qui déclenche l'éxécution de la commande. Il y a donc un système de découpage de *strings*. 
On retrouve un système basique d'allocation de mémoire dynamique. Pourquoi basique car il ré-alloue difficilement la mémoire causant des erreurs de mémoires. Cela n'arrive jamais car l'Os est très peu gourmand en ressources (quelques dizaines d'octets au maximum). Mais il est présent et fonctionnel.<br>
Les ressources en haut a droite représente des informations système (memory manager).<br>
```
heap ... octets //quantité de heap alloué
stack ... octets //distance entre esp et le pointeur initial
dispo ... Mo //ram total de l'ordinateur
tot ... octets//quantité déployé d'adresse même libéré par l'allocateur de mémoire

print ... //position dans la ram du programme d'affichage de texte (print)
```

## Les programmes
Oscour peut lancer des programmes externes, il suffit de rajouter les programmes compilés en code machine
x86 32 bits dans le code final de l os, de verifier sa position et sa taille et d'executer la commande<br>
`load (emplacement) (taille)` puis `run (emplacement ram) (taille)`<br>
Par exemple il y a un programme externe déjà présent dans l'os, on peut le lancer avec:<br>
`load 2c00 49` puis `run (emplacement ram) 49`<br>

Dans un premier temps Oscour va prendre le programme et le mettre dans la heap, il alloue un espace pour 
le programme, il affiche le contenu en hexa du programme et nous donne son adresse dans la heap.<br>
L'execution lance le programme comme une fonction externe. <br>
Ce code asm compile avec [mon Compilateur](https://github.com/MathNosseb/asm-compiler) et peut afficher hello world
```asm
start:
	mov eax, 0x6C6C6548; les lettres Hell en little endian
	mov [0x520], eax; on met les lettres dans la memoire a un espace libre
	;le placement dans la mémoire est fait avec un espace toujours libre mais
	;attention car ça peut corompre la mémoire d'écrire n'importe ou
	;il vaut mieux ecrire dans la stack et recuperer le pointeur avec esp
	mov eax, 0x6F77206F ; lettres o wo
	mov [0x524], eax; placer en memoire
	mov eax, 0x21646C72; rld!
	mov [0x528], eax; placer en memoire
	mov eax, 0x00; 0, fin de string
	mov [0x532], eax; mettre en memoire
	mov eax, [0x504]; mettre l adresse de la fonction sys print OScour dans eax
	mov ecx, 0x520; mettre l adresse de la string dans ecx
	push ecx ; mettre ecx sur la stack
	call eax; appel de la fonction systeme print
	pop ecx ; decrementer le stack pointer
	ret ; revenir au code C
```


## Mon compilateur
J'ai créé un compilateur permettant de créer des programmes pour mon os
[Mon Compilateur](https://github.com/MathNosseb/asm-compiler), ce compilateur permet juste de déplacer
des valeurs dans des registres et la ram, on peut facilement écrire un programme qui affiche du texte
à l'écran avec.

## Disque
L'os a un système de disque, lecture, écriture. On peut lire via l'interface IDE un disque ATA
Pour ecrire je suis en train d'implémenter un système de partition FAT32. L'os gère les partitions avec
MBR, donc 4 secteurs par disque. L'os peut gérer les fonctions, en créer de nouvelles.

## FAT32
Le FAT32 est géré par un premier secteur qui indique comment l'os traite la partition

| OFFSET | TAILLE | VALEUR | UTILISATION | NOM |
| --- | --- | --- | --- | --- |
| 11 | 2 | 512 | Octets par secteur | BPB_BytsPerSec |
| 13 | 1 | 8 | Secteurs par cluster | BPB_SecPerClus |
| 14 | 2 | 32 | Secteurs réservés | BPB_RsvdSecCnt |
| 16 | 1 | 2 | Nombre de FAT | BPB_NumFATs |
| 17 | 2 | 0 | Entrées racine (inutilisé) | BPB_RootEntCnt |
| 19 | 2 | 0 | Total secteurs 16 bits (inutilisé) | BPB_TotSec16 |
| 21 | 1 | 248 | Type de média | BPB_Media |
| 22 | 2 | 0 | Taille FAT 16 bits (inutilisé) | BPB_FATSz16 |
| 24 | 2 | 63 | Secteurs par piste | BPB_SecPerTrk |
| 26 | 2 | 255 | Nombre de têtes | BPB_NumHeads |
| 28 | 4 | 40 | Secteurs précédant la partition | BPB_HiddSec |
| 32 | 4 | À calculer | Nombre total de secteurs | BPB_TotSec32 |
| 36 | 4 | À calculer | Taille d'une FAT en secteurs | BPB_FATSz32 |
| 40 | 2 | 0 | Options des FAT | BPB_ExtFlags |
| 42 | 2 | 0 | Version FAT | BPB_FSVer |
| 44 | 4 | 2 | Cluster du répertoire racine | BPB_RootClus |
| 48 | 2 | 1 | Secteur FSInfo | BPB_FSInfo |
| 50 | 2 | 6 | Secteur de sauvegarde du Boot Sector | BPB_BkBootSec |
| 52 | 12 | 0 | Réservé | BPB_Reserved |

# Mon avis
Ce projet m'a énormément apporté notamment dans les compétences de logique et développement dans le bas niveau (proche de la machine). Je recommanderai ce projet à des personnes expérimentées pour éviter de se décourager comme j'ai pu le faire au début du projet. Si vous souhaitez tout de même réaliser ce projet je recommande de lire beaucoup de documentation sur les fonctionnements de chaque système pour ne pas se faire submerger par les exigences d'un tel projet. C'est un projet qui est vraiment très difficile et qui demande une grande connaissance de technologies difficilement compréhensible, mais cela reste un excellent moyen pour apprendre une grande quantité de choses.

[![Visitors](https://api.visitorbadge.io/api/visitors?path=https%3A%2F%2Fgithub.com%2FMathNosseb%2FOScour&countColor=%23263759)](https://visitorbadge.io/status?path=https%3A%2F%2Fgithub.com%2FMathNosseb%2FOScour)