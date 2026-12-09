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
			//cluster physique 0;   fin de fichier direct, root
			FAT[2] = END_OF_FILE;
			//document
			FAT[3] = END_OF_FILE;
			//test.txt
			FAT[4] = END_OF_FILE;
			write_ata(disk_num, new->start_lba + 32, (uint8_t *)FAT, 512);
			write_ata(disk_num, new->start_lba + 32 + FAT_size, (uint8_t *)FAT, 512);
			uint8_t	root[512];

			memset(root, 0, 512);
			t_directory document = {
				.name = {'D', 'O', 'C', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
				.attributes = 0x10,
				.nt_reserved = 0,
				.creation_time_tenth = 0,
				.creation_time = 0,
				.creation_date = 0,
				.last_access_date = 0,
				.first_cluster_high = 0,
				.write_time = 0,
				.write_date = 0,
				.first_cluster_low = 3,//soit le cluster 1 physique
				.file_size = 0
			};
			memcpy((char *)root, (char *)&document, sizeof(t_directory));
			//ecrit a l emplacement physique cluster 0 et cluster virtuel 2
			write_ata(disk_num, new->start_lba + 32 + FAT_size + FAT_size, root, 512);

			//reference a soi meme
			t_directory current = {
				.name = {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
				.attributes = 0x10,
				.nt_reserved = 0,
				.creation_time_tenth = 0,
				.creation_time = 0,
				.creation_date = 0,
				.last_access_date = 0,
				.first_cluster_high = 0,
				.write_time = 0,
				.write_date = 0,
				.first_cluster_low = 3,
				.file_size = 0
			};
			memset(root, 0, 512);
			t_directory parent = {
				.name = {'.', '.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
				.attributes = 0x10,
				.nt_reserved = 0,
				.creation_time_tenth = 0,
				.creation_time = 0,
				.creation_date = 0,
				.last_access_date = 0,
				.first_cluster_high = 0,
				.write_time = 0,
				.write_date = 0,
				//cluster virtuel 2 soit en physique 0
				.first_cluster_low = 2,//reference au cluster parent, le cluster 2
				.file_size = 0
			};
			memcpy((char *)root, (char *)&current, sizeof(t_directory));
			memcpy((char *)(root + 32), (char *)&parent, sizeof(t_directory));
			//ecrit au cluster 3 soit le 1 physique
			
			//creation d un fichier TEST.TXT avec un hello world
			
			t_directory file = {
				.name = {'T', 'E', 'S', 'T', ' ', ' ', ' ', ' ', 'T', 'X', 'T'},
				.attributes = 0x20,
				.nt_reserved = 0,
				.creation_time_tenth = 0,
				.creation_time = 0,
				.creation_date = 0,
				.last_access_date = 0,
				.first_cluster_high = 0,
				.write_time = 0,
				.write_date = 0,
				.first_cluster_low = 4,
				.file_size = 12
			};
			memcpy((char *)(root + 64), (char *)&file, sizeof(t_directory));
			write_ata(disk_num, new->start_lba + 32 + FAT_size + FAT_size + (1 * 8), root, 512);
			memset(root, 0, 512);
			memcpy((char *)root, "Hello World!", 12);
			write_ata(disk_num, new->start_lba + 32 + FAT_size + FAT_size + (2 * 8), root, 512);
		}
		else
			kprint("Erreur disque trop petit");
		free(new);
	}
	free(parts);
	free(disk_info->name);
	free(disk_info);
}