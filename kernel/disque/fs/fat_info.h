#include "fat32.h"

typedef struct s_fat_info
{
	char		OemName[9];
	uint16_t	BytePerSec;
	uint8_t		SecPerClust;
	uint8_t		NumFATs;
	uint32_t	RootClus;
}	t_fat_info;

t_fat_info  *get_part_info(struct partition FAT_part, int disk_num);
uint32_t    compute_FAT_size(struct partition *part);