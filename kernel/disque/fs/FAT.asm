global fill_FAT_sector

;les arguments sont empilé de droite a gauche
;fill_FAT_sector(void *buffer, uint32_t HiddSec, uint32_t TotSec32, uint32_t FATSz32)
fill_FAT_sector:
	mov eax, [esp + 4];adresse buffer
	mov ecx, [esp + 8];HiddSec
	mov byte [eax], 0xEB;jump to BPB
	mov word [eax + 1], 0x9058;jump to BPB
	mov dword [eax + 3], 0x4F43534F;OEMNAME
	mov dword [eax + 7], 0x20205255;OEMNAME
	mov word [eax + 11], 512;BytsPerSec
	mov byte [eax + 13], 8;SecPerClust
	mov word [eax + 14], 32;RsvdSecCnt
	mov byte [eax + 16], 2;NumFATs
	mov word [eax + 17], 0;RootEntCnt
	mov word [eax + 19], 0;TotSec16
	mov byte [eax + 21], 248;Media
	mov word [eax + 22], 0;FATSz16
	mov word [eax + 24], 63;SecPerTrk
	mov word [eax + 26], 255;NumHeads
	mov dword [eax + 28], ecx;HiddSec
	mov ecx, [esp + 12]
	mov dword [eax + 32], ecx;TotSec32
	mov ecx, [esp + 16]
	mov dword [eax + 36], ecx;FATSz32
	mov word [eax + 40], 0;ExtFlags
	mov word [eax + 42], 0;FSVer
	mov dword [eax + 44], 2;RootClus
	mov word [eax + 48], 1;FSInfo
	mov word [eax + 50], 6;BkBootSec
	mov dword [eax + 52], 0;Reserved
	mov dword [eax + 56], 0;Reserved
	mov dword [eax + 60], 0;Reserved
	mov byte [eax + 64], 128;DrvNum
	mov byte [eax + 65], 0;Reserved1
	mov byte [eax + 66], 41;BootSig
	mov dword [eax + 67], 0x16092008;VolID A CHANGER VERS UNE VALEUR ALEATOIRE
	mov dword [eax + 71], 0x20202053;VolLab
	mov dword [eax + 75], 0x20202020;VolLab
	mov word  [eax + 79], 0x2020;VolLab
	mov byte  [eax + 81], 0x20;VolLab
	mov dword [eax + 82], 0x33544146;FilSysType
	mov dword [eax + 86], 0x20202032;FilSysType
	mov word [eax + 510], 0xAA55;BootSign
	ret