# Oscour

Système d'exploitation x86 développé dans un but éducatif sur trois ans (entre mes 15 et 18 ans) pour comprendre le fonctionnement bas niveau d'un ordinateur.<br>
*README entièrement écrit à la main*

![demo](Gif/presentation.gif)

```mermaid
	flowchart TD

	subgraph group_startup["Startup and shell"]
	node_kernel["Kernel entry<br/>[kernel.c]"]
	node_banner["Startup banner<br/>[banner.c]"]
	node_shell["Interactive shell<br/>[shell.c]"]
	node_manual["Command manual<br/>[man.c]"]
	node_programs["External programs<br/>[programs.c]"]
	end

	subgraph group_hardware["Hardware I/O"]
	node_keyboard["Keyboard polling<br/>[keyboard.c]"]
	node_vga["VGA text output<br/>[vga.c]"]
	end

	subgraph group_storage["Disk and filesystem"]
	node_disk["ATA disk I/O<br/>[disk.c]"]
	node_diskinfo["Disk information<br/>[disk_infos.c]"]
	node_partitions["MBR partitions<br/>[partitions.c]"]
	node_fat32["FAT32 support<br/>[fat32.c]"]
	end

	subgraph group_memory["Memory management"]
	node_memoryinit["Memory initialization<br/>[mem.c]"]
	node_e820["E820 memory map<br/>[e820.c]"]
	node_allocator["Heap allocator<br/>[allocator.c]"]
	node_meminfo["Memory information<br/>[mem_info.c]"]
	end

	subgraph group_runtime["Kernel services"]
	node_interrupts["Interrupt handling<br/>[interuption.c]"]
	node_interruptlist["Interrupt list<br/>[list_interupt.c]"]
	node_strings["String utilities<br/>[string.c]"]
	node_hex["Hex utilities<br/>[hex.c]"]
	node_lists["List utilities<br/>[list.c]"]
	node_structures["Low-level types and I/O<br/>[struct.c]"]
	end

	node_bootloader(("Bootloader"))
	node_user(("Shell user"))
	node_diskdevice[("ATA disk")]

	node_bootloader -->|"loads and jumps"| node_kernel
	node_kernel -->|"shows banner"| node_banner
	node_kernel -->|"initializes"| node_interrupts
	node_kernel -->|"initializes"| node_memoryinit
	node_kernel -->|"creates partition"| node_fat32
	node_kernel -->|"enters loop"| node_shell
	node_user -->|"enters commands"| node_shell
	node_shell -->|"polls input"| node_keyboard
	node_shell -->|"routes help"| node_manual
	node_shell -->|"routes commands"| node_programs
	node_shell -->|"displays output"| node_vga
	node_kernel -.->|"prints startup details"| node_vga
	node_memoryinit -->|"reads memory map"| node_e820
	node_memoryinit -->|"uses heap allocator"| node_allocator
	node_memoryinit -->|"uses memory info"| node_meminfo
	node_disk -->|"reads and writes"| node_diskdevice
	node_disk -->|"uses partition data"| node_partitions
	node_diskinfo -->|"queries disk I/O"| node_disk
	node_fat32 -.->|"uses disk interface"| node_disk
	node_interrupts -->|"uses registry"| node_interruptlist

	click node_kernel "https://github.com/mathnosseb/oscour/blob/main/kernel/kernel.c"
	click node_banner "https://github.com/mathnosseb/oscour/blob/main/kernel/app/banner.c"
	click node_shell "https://github.com/mathnosseb/oscour/blob/main/kernel/app/shell.c"
	click node_manual "https://github.com/mathnosseb/oscour/blob/main/kernel/app/man.c"
	click node_programs "https://github.com/mathnosseb/oscour/blob/main/kernel/app/programs.c"
	click node_keyboard "https://github.com/mathnosseb/oscour/blob/main/kernel/input/keyboard.c"
	click node_vga "https://github.com/mathnosseb/oscour/blob/main/kernel/output/vga.c"
	click node_disk "https://github.com/mathnosseb/oscour/blob/main/kernel/disque/disk.c"
	click node_diskinfo "https://github.com/mathnosseb/oscour/blob/main/kernel/disque/disk_infos.c"
	click node_partitions "https://github.com/mathnosseb/oscour/blob/main/kernel/disque/partitions.c"
	click node_fat32 "https://github.com/mathnosseb/oscour/blob/main/kernel/disque/fs/fat32.c"
	click node_memoryinit "https://github.com/mathnosseb/oscour/blob/main/kernel/mem/mem.c"
	click node_e820 "https://github.com/mathnosseb/oscour/blob/main/kernel/mem/e820.c"
	click node_allocator "https://github.com/mathnosseb/oscour/blob/main/kernel/mem/allocator.c"
	click node_meminfo "https://github.com/mathnosseb/oscour/blob/main/kernel/mem/mem_info.c"
	click node_interrupts "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/interuptions/interuption.c"
	click node_interruptlist "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/interuptions/list_interupt.c"
	click node_strings "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/string.c"
	click node_hex "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/hex.c"
	click node_lists "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/list.c"
	click node_structures "https://github.com/mathnosseb/oscour/blob/main/kernel/sys/struct.c"

	classDef toneNeutral fill:#f8fafc,stroke:#334155,stroke-width:1.5px,color:#0f172a
	classDef toneBlue fill:#dbeafe,stroke:#2563eb,stroke-width:1.5px,color:#172554
	classDef toneAmber fill:#fef3c7,stroke:#d97706,stroke-width:1.5px,color:#78350f
	classDef toneMint fill:#dcfce7,stroke:#16a34a,stroke-width:1.5px,color:#14532d
	classDef toneRose fill:#ffe4e6,stroke:#e11d48,stroke-width:1.5px,color:#881337
	classDef toneIndigo fill:#e0e7ff,stroke:#4f46e5,stroke-width:1.5px,color:#312e81
	classDef toneTeal fill:#ccfbf1,stroke:#0f766e,stroke-width:1.5px,color:#134e4a
	class node_kernel,node_banner,node_shell,node_manual,node_programs,node_user toneBlue
	class node_keyboard,node_vga,node_diskdevice toneAmber
	class node_disk,node_diskinfo,node_partitions,node_fat32 toneMint
	class node_memoryinit,node_e820,node_allocator,node_meminfo toneRose
	class node_interrupts,node_interruptlist,node_strings,node_hex,node_lists,node_structures,node_bootloader toneIndigo
```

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

### Fonctionnalités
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

### Technologies
- x86 Assembly
- x86 Machine Code
- C
- NASM
- GCC
- QEMU
- MAKEFILE

### Compilation
`make` tout compiler et démarrer <br>
`make programs` compiler uniquement le programme externe <br>
`make link` link l'os <br>
`make k_binary` passer de l *elf* en *bin* <br>
`make clean` supprimer les fichiers de compilations <br>
`make flcean` `clean` + sup tous les fichiers de `Binaries/` <br>
`make re` `fclean` et `all` <br>
Compilation avec `make compile` et démarrage avec `make run` ou `make` pour compiler + execution

# Documentation technique

## Le bootloader
Le bootloader est la partie la plus vielle et la plus commenté du code, elle a été réalisé à partir de tutoriels pour apprendre à coder en assembleur puis modifié et adapté à mes besoins. Dernièrement j'ai copié collé un morceau de code de [OsDev](https://wiki.osdev.org/Expanded_Main_Page) pour récupérer des informations sur la ram disponible et autres informations systèmes en utilisant la fonction *BIOS* `e820`<br>

Une entrée `e820` :
```C
struct e820_entry
{
	uint64_t base;//Base address
	uint64_t length;// Length of "region" (if this value is 0, ignore the entry)
	uint32_t type;//Region "type"
	//Type 1: Usable (normal) RAM
	//Type 2: Reserved - unusable
	//Type 3: ACPI reclaimable memory
	//Type 4: ACPI NVS memory
	//ype 5: Area containing bad memory
	uint32_t acpi;
} __attribute__((packed));
```
Le bootloader est codé en assembleur. Chaque étape du boot est documenté dans le code, de l'initialisation des registres et de l'offset au jump kernel en passant par la tables GDT. <br>
La table GDT est l'unique partie du bootloader que je ne maîtrise pas encore bien car c'est une partie qui indique les règles sur la répartition de la ram par l'OS, mais c'est une technologie qu'on utilise pas car maintenant il y a la pagination.<br>

Mon implémentation de la GDT :
```asm
; ---------------------
; GDT : placer après le code (ou dans un segment dédié)
; ---------------------
;Totalement copié collé de github copilot (merci mon gars)
gdt_start:
	dq 0x0000000000000000        ; Null descriptor
	dq 0x00CF9A000000FFFF        ; Code segment (base=0, limit=4GB, exec/read)
	dq 0x00CF92000000FFFF        ; Data segment (base=0, limit=4GB, read/write)
gdt_end:

gdt_descriptor:
	dw gdt_end - gdt_start - 1   ; Limit (taille - 1)
	dd gdt_start                 ; Adresse base
```
Donc l'os initialise la RAM de manière a faire chevaucher le code exécutable et les données lisible en vu de l'implémentation futur de pagination<br>
Tout le code vient de moi  sauf la partie pour récupérer les infos de la ram qui a été fait avec le site OSDev a partir de [cette page](https://wiki.osdev.org/Detecting_Memory_(x86)#BIOS_Function:_INT_0x15,_EAX_=_0xE820)
Le bootloader fait exactement 512 octets ce qui est nécessaire pour booter.<br>
Il doit se finir par `55 AA` Pour être détecté comme bootable.<br>
Les partitions sont placé dans le bootsector [voir disque](#Disque)

## Le kernel
Je ne vais pas revenir sur chaque fichiers et fonctions du kernel mais il fonctionne ainsi:<br>
Le kernel.c est le fichier qui est executé en premier, la fonction `_start()` est la fonction d'entrée du code et est placé à *0x1000* soit à 1 Ko.<br> Tout le kernel est chargé dans la ram à cet endroit.

### Clavier
Le clavier est lu **par polling** (aucune interruption). Le code utilise les **scancodes set 1** et une table **QWERTY US**.

Constantes :
| Constante | Valeur | Touche |
|---|---|---|
| `SC_BACKSPACE` | `0x0E` | Retour arrière |
| `SC_TAB` | `0x0F` | Tabulation |
| `SC_ENTER` | `0x1C` | Entrée |
| `SC_SPACE` | `0x39` | Espace |

Le clavier est principalement géré par ces fonctions :<br>
```C
//Lit le registre d'état 0x64. Renvoie 1 si le bit 0 est à 1 (un octet attend sur 0x60), sinon 0
int detect_buffer();
//Lit 0x60. Variables locales : scanCode (octet brut)
//key (scanCode & 0x7F, le code de la touche)
//bit7 (1 = touche relâchée, 0 = touche pressée)
//Renvoie key uniquement au relâchement, à l'appui, renvoie 0xFF que le shell ignore
uint8_t get_scancode();
// Converti les scancode en lettre
char scanCodeToChar(uint8_t scanCode);
```
```
Appui sur 'a'     → octet 0x1E (bit7=0) → get_scancode() = 0xFF (ignoré)
Relâche de 'a'    → octet 0x9E (bit7=1) → get_scancode() = 0x1E → scanCodeToChar = 'a'
```

Conséquences : pas d'auto-répétition, et le caractère apparaît au relâchement. Les touches étendues (préfixe `0xE0`, flèches…) ne sont pas gérées.

| Scancodes | Caractères |
|---|---|
| `0x02`–`0x0B` | `1 2 3 4 5 6 7 8 9 0` |
| `0x10`–`0x19` | `q w e r t y u i o p` |
| `0x1E`–`0x26` | `a s d f g h j k l` |
| `0x2C`–`0x32` | `z x c v b n m` |
| `SC_SPACE` / `SC_TAB` / `SC_ENTER` / `SC_BACKSPACE` | `' '` / `'\t'` / `'\n'` / `'\b'` |
| autre | `0` (ignoré par le shell) |

Pas de Shift, pas de majuscules, pas de ponctuation. Sur un clavier physique AZERTY, la touche étiquetée `A` renvoie `'q'`.

### Disque
L'os a un système de disque, lecture, écriture. On peut lire via l'interface IDE un disque ATA.<br>
Pour ecrire je suis en train d'implémenter un système de partition FAT32.<br>
L'os gère les partitions avec MBR, donc 4 secteurs par disque. L'os peut gérer les fonctions, en créant de nouvelles.

### Partitions
Une partition en ASM et la structure d'une partition en C :
```asm
db 0x80;partition bootable
db 0xFF, 0xFF, 0xFF;start CHS inactif
db 0xDA;type de partition (ici raw data)
db 0xFF, 0xFF, 0xFF; end CHS inactif
dd 0x00000000; start LBA
dd 0x00000001; nombre de secteurs
```
```C
struct  partition
{
	uint8_t		flag;
	uint8_t		start_high_chs;
	uint16_t	start_low_chs;
	uint8_t		partition_type;
	uint8_t		end_high_chs;
	uint16_t	end_low_chs;
	uint32_t	start_lba;
	uint32_t	sec_count;
}__attribute__((packed));
```

### FAT32
Le FAT32 est géré par un premier secteur qui indique comment l'os traite la partition
[La documentation de FAT](https://academy.cba.mit.edu/classes/networking_communications/SD/FAT.pdf)
(voir [page 7](https://academy.cba.mit.edu/classes/networking_communications/SD/FAT.pdf#page=7) pour le boot sector et BPB)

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
| 28 | 4 | À calculer | Secteurs précédant la partition | BPB_HiddSec |
| 32 | 4 | À calculer | Nombre total de secteurs | BPB_TotSec32 |
| 36 | 4 | À calculer | Taille d'une FAT en secteurs | BPB_FATSz32 |
| 40 | 2 | 0 | Options des FAT | BPB_ExtFlags |
| 42 | 2 | 0 | Version FAT | BPB_FSVer |
| 44 | 4 | 2 | Cluster du répertoire racine | BPB_RootClus |
| 48 | 2 | 1 | Secteur FSInfo | BPB_FSInfo |
| 50 | 2 | 6 | Secteur de sauvegarde du Boot Sector | BPB_BkBootSec |
| 52 | 12 | 0 | Réservé | BPB_Reserved |
| 64 | 1 | 128 | Numéro du lecteur physique | BS_DrvNum |
| 65 | 1 | 0 | Réservé | BS_Reserved1 |
| 66 | 1 | 41 | Signiature | BS_BootSig |
| 67 | 4 | A généré | Identifiant du volume | BS_VolID |
| 71 | 11 | A généré | Nom du volume | BS_VolLab |
| 82 | 8 | `FAT32   ` | Type de système de fichier | BS_FilSysType |
| 90 | 420 | 0 | Code du bootloader FAT32 | BS_BootCode |
| 510 | 2 | 0xAA55 | Signature de boot | BS_BootSign |

Attention a spécifier une taille de disque de plus de 65 525 clusters
si vous montez le .bin sinon il peut y avoir des comportements indéfinis.

```
This is the one and only way that FAT type is determined. There is no such thing as a FAT12 volume
that has more than 4084 clusters. There is no such thing as a FAT16 volume that has less than 4085
clusters or more than 65,524 clusters. There is no such thing as a FAT32 volume that has less than
65,525 clusters. If you try to make a FAT volume that violates this rule, Microsoft operating systems
will not handle them correctly because they will think the volume has a different type of FAT than
what you think it does.
```

### Map Mémoire
La map de la mémoire au boot avant de passer en mode `protégé`
```
ADRESSE PHYSIQUE                         MÉMOIRE
────────────────────────────────────────────────────────
0x00000000 ┌──────────────────────────┐
           │ Real Mode IVT            │  1 KB
           │ Interrupt Vector Table   │
0x00000400 ├──────────────────────────┤
           │ BDA (BIOS Data Area)     │  256 B
0x00000500 ├──────────────────────────┤
           │                          │
           │                          │
           │      Usable Memory       │  510.75 KB
           │                          │
0x00007C00 │  ┌────────────────────┐  │
           │  │     Bootloader     │  │  512 B
0x00007E00 │  └────────────────────┘  │
           │                          │
0x00080000 ├──────────────────────────┤
           │ EBDA                     │  128 KB
           │ Extended BIOS Data Area  │
0x000A0000 ├──────────────────────────┤
           │ Video Memory             │  128 KB
           │                          │
           │  0xB0000 - 0xB7FFF       │
           │  Monochrome Video Memory │
           │                          │
           │  0xB8000 - 0xBFFFF       │
           │  Color Video Memory      │
0x000C0000 ├──────────────────────────┤
           │ Video BIOS               │  32 KB
0x000C8000 ├──────────────────────────┤
           │ BIOS Expansions          │  160 KB
0x000F0000 ├──────────────────────────┤
           │ Motherboard BIOS         │  64 KB
0x00100000 └──────────────────────────┘
           1 MB
```

### Le Shell
Il y a un minishell qui n'est pas en user-space mais qui sert à rendre l'Os utilisable.
| Commande | Paramètres | Utilisation |
| --- | --- | --- |
| `man` | `Commande` | Affiche la documentation de la <br>commande passé en argument |
| `clear` | `None` | Efface l'écran |
| `echo` | `Text` | Affiche le texte passé en argument |
| `info` | `None` | Affiche la bannière d'Oscour |
| `allocate` | `Size` | Alloue la quantité de mémoire passé<br> en argument dans la heap |
| `free` | `Adress` | Libère la mémoire à l'adresse passé<br> en argument |
| `dump` | `None` | Dump la heap |
| `monitor` | `None` | Affiche les ressources de l'ordinateur |
| `run` | `Adress` | Exécute le code a l'adresse passé<br> en argument |
| `ata` | `Action`<br> `Disk num`<br> `Start LBA`<br> `Sectors count` | Affiche ou  charge un nombre<br> de secteur d'un disque |
| `disk` | `Action`<br> `depend (go man)` | Gère les disque et les partitions |
| `shutdown` | `None` | Arrête l'ordinateur |

### Erreurs kernel
```c
void KERNEL_PANIC(const char *s)
```

Affiche la tête de mort rouge (`kernel_panic_art`), puis `"KERNEL PANIC"` et le message `s` en rouge, puis boucle sur `hlt` pour toujours.

| Message | Émetteur | Cause |
|---|---|---|
| `finder canarie` | `find_free_bloc` | Canari du bloc visité corrompu |
| `canarie suivant` | `find_free_bloc` | Canari du bloc suivant corrompu (typiquement un débordement du bloc courant) |
| `ALLOCATION trop petite` | `allocate` | `size < 0` (le message est trompeur : la taille est négative, pas petite) |
| `Memoire pleine` | `allocate` | La heap ne peut plus s'étendre |
| `FREE hors tas` | `free` | Adresse inférieure au début de la heap |
| `FREE canarie` | `free` | Pas de canari valide en `adr - 28` (mauvaise adresse ou corruption) |
| `FREE double free` | `free` | Bloc déjà libre |
| `Erreur Canarie dans coalition memoire` | `mem_coalition` | Canari corrompu rencontré pendant la fusion |
| `pas assez de ram` | `set_e820_entries` | Aucune région utilisable avec `base != 0` |
| `DIVISION PAR 0 EN RING 0`| *Intéruptions* |Division par 0 en ring 0|
| `BOUND RANGE EXCEED` | *Interruptions* | Dépassement de limite de plage |
| `INSTRUCTION INVALIDE` | *Interruptions* | Instruction processeur invalide |
| `DOUBLE FAULT` | *Interruptions* | Double faute : une exception survient pendant le traitement d'une autre exception |
| `TSS INVALIDE` | *Interruptions* | Segment TSS invalide |
| `STACK SEGMENT FAULT` | *Interruptions* | Erreur liée au segment de pile |
| `GENERAL PROTECTION FAULT` | *Interruptions* | Violation générale de protection mémoire ou de privilèges |
| `PAGE FAULT` | *Interruptions* | Accès mémoire invalide ou non autorisé |
| `ALIGNEMENT CHECK` | *Interruptions* | Accès mémoire non aligné |
| `CONTROL PROTECTION EXCEPTION` | *Interruptions* | Violation d'une protection liée au flot de contrôle |

## Les programmes
Oscour peut lancer des programmes externes, il suffit de rajouter les programmes compilés en code machine
x86 32 bits dans le code final de l os, de verifier sa position et sa taille et d'executer la commande<br>
`ata load (disque) (lba) (taille)` puis `run (emplacement ram)`<br>
Par exemple il y a un programme externe déjà présent dans l'os, on peut le lancer avec:<br>
`ata load 1 0 1` puis `run (emplacement ram)`<br>
Pour obtenir l'adresse dans la ram il suffit de faire `dump` pour dump la heap et voir ou a été alloué le code

Le programme qui est exécuté est codé en asm et compilé avec mon propre compilateur<br>
(code changé pour repasser temporairement a une compilation standart avec `nasm`)<br>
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

### Mon compilateur
J'ai créé un compilateur permettant de créer des programmes pour mon os
[Mon Compilateur](https://github.com/MathNosseb/asm-compiler), ce compilateur permet juste de déplacer
des valeurs dans des registres et la ram, on peut facilement écrire un programme qui affiche du texte
à l'écran avec.<br>
Pour le moment il est codé en python mais par la suite il sera porté en C et le code pourra être compilé depuis mon OS.

## Chronologie
Ce projet a débuté il y a un moment, en 2024 quand j'avais 15 ans, ce projet à d'abord été un moyen d'apprendre l'assembleur et les systèmes qui font fonctionner un ordinateur.<br>
En 2024 je crée la première version qui se base grandement sur de l'IA et pas beaucoup sur mes connaissances personnelles. Je suis resté longtemps bloqué sur des bugs qui étaient lié à des manques de connaissance comme par exemple le nombre de secteurs lu bloqué à deux. J'ai suivi des tutoriels simple pour permettre de créer un bootloader qui boot sur un kernel basique mais en étant bloqué à 2 secteurs lu.<br>
La première version du code est dans une autre branche du projet `OsCour-v1`<br>
Le projet n'est pas allé plus loin qu'un simple bootloader bien trop complexe qui boot sur un kernel très minimaliste avec uniquement la possibilité d'écrire quelques caractères à l'écran.<br>
Puis plus tard en 2025 je reprend le projet en voulant le recoder en apprenant réellement. Je repars d'une base saine et commence à apprendre le fonctionnement d'un bootloader, d'une table **GDT**, des **rings** . J'apprend notament comment lire depuis le disque avec **CHS** et je tien un carnet de notes avec des compétences acquise.<br>J'essaye d'utiliser l'IA un minimum et de m'appuyer sur 
[OsDev](https://wiki.osdev.org/Expanded_Main_Page). Malheuresement je reste bloqué sur des bugs qui me semblaient illogique (encore l'erreur des secteurs) j'abandonne donc le projet.<br>
2026 je réouvre le projet avec maintenant une meilleure connaissance du C et de l'assembleur et je remarque en relisant le code que seulement deux secteurs sont lu ce qui cause des problèmes. Je décide de repartir sur le projet avec uniquement mon ancien bootloader qui fonctionne très bien et que j'ai par la suite amélioré.

## Rapport à l'IA
J'ai voulu approfondir mes connaissances avec l'aide de l'ia sans être dépendant, elle me sert uniquement à apprendre et pas à écrire du code bêtement. Je voulais vraiment comprendre par moi même le code.
Alors chaque ligne de code est comprise et je comprend absolument tout le code même si des parties sont assistés avec de l'ia.<br>
Le soucis de l'Osdev c'est la complexité à trouver de la documentation qui ne soit pas le manuel de 5364 pages d'intel. <br>
Pour trouver comment faire tel action l'utilisation de l'IA est très importante et permet de me donner de la doc plus accessible et plus compréhensible<br>
[si ça vous intéresse de voir la fameuse doc d'intel](https://cdrdv2.intel.com/v1/dl/getContent/671200?utm_source=chatgpt.com)

# Mon avis
Ce projet m'a énormément apporté notamment dans les compétences de logique et développement dans le bas niveau (proche de la machine). Je recommanderai ce projet à des personnes expérimentées pour éviter de se décourager comme j'ai pu le faire au début du projet. Si vous souhaitez tout de même réaliser ce projet je recommande de lire beaucoup de documentation sur les fonctionnements de chaque système pour ne pas se faire submerger par les exigences d'un tel projet. C'est un projet qui est vraiment très difficile et qui demande une grande connaissance de technologies difficilement compréhensible, mais cela reste un excellent moyen pour apprendre une grande quantité de choses.

# Sources

 - [FAT documentation](https://www.ercankoclar.com/wp-content/uploads/2017/11/Microsoft-Extensible-Firmware-Initiative-FAT32-File-System-Specification-ANA-KAYNAK.pdf)
 - [FAT32 documentation](https://www.ercankoclar.com/wp-content/uploads/2017/11/Microsoft-Extensible-Firmware-Initiative-FAT32-File-System-Specification-ANA-KAYNAK.pdf)

[![Visitors](https://api.visitorbadge.io/api/visitors?path=https%3A%2F%2Fgithub.com%2FMathNosseb%2FOScour&countColor=%23263759)](https://visitorbadge.io/status?path=https%3A%2F%2Fgithub.com%2FMathNosseb%2FOScour)
