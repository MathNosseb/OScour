#include "fat32.h"

void	fill_FAT_sector(void *adr, uint32_t HiddSec, uint32_t TotSec32, uint32_t FATSz32);

static uint32_t	compute_FAT_size(struct partition *part)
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

void	create_fat32_partition(int disk_num)
{
	struct partition	*parts;
	struct partition	*new;
	struct t_disk_info	*disk_info;
	int					i;
	uint32_t			start_lba;
	uint32_t			sec_count;
	int					success;
	char				buff[512];
	
	start_lba = 0;
	success = 0;
	i = 0;
	new = NULL;
	disk_info = get_disk_info(disk_num);
	if (!disk_info)
	{
		kprint("Echec de la création de partition\n");
		return ;
	}
	parts = disk_info->part;
	sec_count = disk_info->sector_number;
	while (i < 4 && !success)
	{
		if (parts[i].partition_type == 0x00)
		{
			new = create_partition(disk_num, start_lba, sec_count, i);
			if (!new)
				kprint("Echec de la création de partition\n");
			else
				success = 1;
			break;
		}
		else
		{
			sec_count -= parts[i].sec_count;
			start_lba += parts[i].sec_count;
		}
		i++;
	}
	if (!success)
		kprint("Aucune partition de libre\n");
	if (new)
	{
		uint32_t FAT_size = compute_FAT_size(new);
		if (FAT_size)
		{
			memset(&buff, 0, 512);
			kput_number(new->start_lba);
			fill_FAT_sector(&buff, new->start_lba, new->sec_count, FAT_size);
			write_ata(disk_num, new->start_lba, (uint8_t *)&buff, 512);
			uint32_t FAT[128];
			memset(&FAT, 0, 512);
			FAT[0] = 0x0FFFFFF8;
			FAT[1] = 0x0FFFFFFF;
			FAT[2] = 0x0FFFFFF8;
			write_ata(disk_num, new->start_lba + 32, (uint8_t *)&FAT, 512);
			write_ata(disk_num, new->start_lba + 32 + FAT_size, (uint8_t *)&FAT, 512);
		}
		else
			kprint("Erreur disque trop petit");
		free(new);
	}
	free(parts);
	free(disk_info->name);
	free(disk_info);
}