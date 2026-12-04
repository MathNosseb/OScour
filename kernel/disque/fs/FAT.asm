global fill_FAT_sector

fill_FAT_sector:
	mov eax, [esp + 4]
	mov byte [eax], 0xEB;jump to BPB
	mov word [eax + 1], 0x9058;jump to BPB
	mov dword [eax + 3], 0x4F43534F;OEMNAME
	mov dword [eax + 7], 0x20205255;OEMNAME
	mov word [eax + 11], 512;BytsPerSec
	mov byte [eax + 13], 8;SecPerClust
	ret