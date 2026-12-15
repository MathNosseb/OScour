#include "fat32.h"

typedef struct s_fat_info
{
	char		OemName[9];
	uint16_t	BytePerSec;
	uint16_t	RsvdSecCnt;
	uint8_t		SecPerClust;
	uint8_t		NumFATs;
	uint32_t	RootClus;
	uint32_t	FATSz32;
}	t_fat_info;

t_fat_info  *get_FAT_info(struct partition FAT_part, int disk_num);
uint32_t    compute_FAT_size(struct partition *part);