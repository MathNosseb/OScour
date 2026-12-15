#include "fat32.h"
#include "fat_info.h"

void	fill_FAT_sector(void *adr, uint32_t HiddSec, uint32_t TotSec32, uint32_t FATSz32);

static void	initialize_FAT_sector(int disk_num, uint32_t FATSz32, struct partition *new)
{
	uint8_t		BPB[512];
	uint32_t	FAT[128];

	memset(BPB, 0, 512);
	memset(FAT, 0, 512);
	fill_FAT_sector(BPB, new->start_lba, new->sec_count, FATSz32);
	write_ata(disk_num, new->start_lba, BPB, 512);
	FAT[0] = 0x0FFFFFF8;
	FAT[1] = END_OF_FILE;
	//cluster physique 0;   fin de fichier direct, root
	FAT[2] = END_OF_FILE;
	write_ata(disk_num, new->start_lba + 32, (uint8_t *)FAT, 512);
	write_ata(disk_num, new->start_lba + 32 + FATSz32, (uint8_t *)FAT, 512);
}

static struct partition	*find_first_free_partition(struct t_disk_info *disk)
{
	int					i;
	uint32_t			start_lba;
	uint32_t			sec_count;
	struct partition	*new;
	struct partition	*parts;

	i = 0;
	new = NULL;
	start_lba = 0;
	sec_count = disk->sector_number;
	parts = disk->parts;
	while (i < 4 && !new)
	{
		if (parts[i].partition_type == 0x00)
		{
			new = create_partition(disk->disk_number, start_lba, sec_count, i);
			if (!new)
			{
				kprint("Echec de la création de partition\n");
				return (NULL);
			}
			return (new);
		}
		else
		{
			sec_count -= parts[i].sec_count;
			start_lba += parts[i].sec_count;
		}
		i++;
	}
	kprint("Aucune partition de libre\n");
	return (NULL);
}

struct partition	*create_fat32_partition(int disk_num)
{
	uint32_t			FAT_size;
	struct partition	*new;
	struct t_disk_info	*disk_info;

	disk_info = get_disk_info(disk_num);
	new = NULL;
	if (!disk_info)
	{
		kprint("Echec de la création de partition\n");
		return (NULL);
	}
	new = find_first_free_partition(disk_info);
	if (new)
	{
		FAT_size = compute_FAT_size(new);
		if (FAT_size)
			initialize_FAT_sector(disk_num, FAT_size, new);	
		else
			kprint("Erreur disque trop petit");			
	}
	free(disk_info->parts);
	free(disk_info->name);
	free(disk_info);
	return (new);
}