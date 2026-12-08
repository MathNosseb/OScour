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
			fill_FAT_sector(&buff, new->start_lba, new->sec_count, FAT_size);
			write_ata(disk_num, new->start_lba, (uint8_t *)&buff, 512);
			uint32_t FAT[128];
			memset(&FAT, 0, 512);
			FAT[0] = 0x0FFFFFF8;
			FAT[1] = END_OF_FILE;
			FAT[2] = END_OF_FILE;
			FAT[3] = END_OF_FILE;
			FAT[4] = END_OF_FILE;
			write_ata(disk_num, new->start_lba + 32, (uint8_t *)&FAT, 512);
			write_ata(disk_num, new->start_lba + 32 + FAT_size, (uint8_t *)&FAT, 512);
			t_directory directory;
			directory.attributes = 0x10;
			directory.nt_reserved = 0;
			directory.creation_time_tenth = 0;
			directory.creation_date = 0;
			directory.creation_time = 0;
			directory.last_access_date = 0;
			directory.first_cluster_high = (uint32_t)4 >> 16;
			directory.first_cluster_low = (uint32_t)4 & 0xFFFF;
			directory.write_date = 0;
			directory.write_time = 0;
			directory.file_size = 0;
			memcpy(directory.name, "DOSSIER    ", 11);
			uint32_t	start_data_lba = new->start_lba + 32 + FAT_size + FAT_size;
			//+ 8 pour etre a cluster[1]
			//cluster 0 reservé
			//cluster 1 reservé
			write_ata(disk_num, start_data_lba, (uint8_t *)&directory, sizeof(directory));
			char buffer[512];
			memset(buffer, 0, sizeof(buffer));
			t_directory current = {
				.name = {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
				.attributes = 0x10,
				.nt_reserved = 0,
				.creation_time_tenth = 0xAF,
				.creation_time = 0xBE1A,
				.creation_date = 0x875D,
				.last_access_date = 0x875D,
				.first_cluster_high = 0,
				.write_time = 0xBE1A,
				.write_date = 0x875D,
				.first_cluster_low = 4,
				.file_size = 0
			};

			t_directory parent = {
				.name = {'.', '.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
				.attributes = 0x10,
				.nt_reserved = 0,
				.creation_time_tenth = 0xAF,
				.creation_time = 0xBE1A,
				.creation_date = 0x875D,
				.last_access_date = 0x875D,
				.first_cluster_high = 0,
				.write_time = 0xBE1A,
				.write_date = 0x875D,
				.first_cluster_low = 0,
				.file_size = 0
			};
			memcpy(buffer, (char *)&current, sizeof(t_directory));
			memcpy(buffer + sizeof(t_directory), (char *)&parent, sizeof(t_directory));
			write_ata(disk_num, start_data_lba + 16, (uint8_t *)&buffer, 512);
	
		}
		else
			kprint("Erreur disque trop petit");
		free(new);
	}
	free(parts);
	free(disk_info->name);
	free(disk_info);
}