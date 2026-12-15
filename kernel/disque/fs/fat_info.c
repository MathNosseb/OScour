#include "fat32.h"
#include "fat_info.h"

t_fat_info	*get_FAT_info(struct partition FAT_part, int disk_num)
{
	t_fat_info  *fat_info;
	uint8_t     *BPB;

	BPB = load_ata(disk_num, FAT_part.start_lba, 1);
	if (!BPB)
	{
		kprint("Impossible de charger BPB\n");
		return (NULL);
	}
	fat_info = allocate(sizeof(t_fat_info));
	if (!fat_info)
	{
		kprint("Erreur d'allocation pour fat_info\n");
		free(BPB);
		return (NULL);
	}
	memcpy(fat_info->OemName, (char *)(BPB + 3), 8);
	fat_info->OemName[8] = '\0';
	memcpy((char *)fat_info->BytePerSec, (char *)(BPB + 11), 2);
	memcpy((char *)fat_info->SecPerClust, (char *)(BPB + 13), 1);
	memcpy((char *)fat_info->RsvdSecCnt, (char *)(BPB + 14), 2);
	memcpy((char *)fat_info->NumFATs, (char *)(BPB + 16), 1);
	memcpy((char *)fat_info->RootClus, (char *)(BPB + 44), 4);
	memcpy((char *)fat_info->RsvdSecCnt, (char *)(BPB + 14), 2);
	free(BPB);
	return(fat_info);
}

uint32_t	compute_FAT_size(struct partition *part)
{
	uint32_t	max_sectors;
	uint32_t	nbr_clusters;
	//64 bits car les calculs intermediaires peuvent depasser
	uint64_t	size_FAT;

	nbr_clusters = 0;
	size_FAT = ((nbr_clusters + 2) * 4 + 511) / 512;
	max_sectors = part->sec_count;
	while (RESERVED_SECTOR + size_FAT * 2 + nbr_clusters * SECTORS_PER_CLUSTER < max_sectors)
	{
		nbr_clusters++;
		size_FAT = ((nbr_clusters + 2) * 4 + 511) / 512;
	}
	if (!nbr_clusters)
		return (0);
	return (size_FAT);
}