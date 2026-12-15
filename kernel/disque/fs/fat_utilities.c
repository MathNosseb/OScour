#include "fat32.h"
#include "fat_info.h"

uint32_t	find_free_cluster(t_partition *part, int disk_number)
{
	uint32_t	cluster;
	t_fat_info	*fat_info;
	uint32_t	*FAT;

	
	fat_info = get_FAT_info(*part, disk_number);
	if (!fat_info)
		return (0);
	FAT = load_ata(disk_number, part->start_lba + fat_info->RsvdSecCnt, fat_info->FATSz32);
	if (!FAT)
	{
		free(fat_info);
		return (0);
	}
	cluster = fat_info->RootClus;
	while (cluster < fat_info->FATSz32 * fat_info->BytePerSec / 4)
	{
		//4 premiers bits reserve + uniquement les secteurs utilisables
		if (!(FAT[cluster] > 0x0FFFFFF0 && FAT[cluster] < 0x0FFFFFF6) &&
			FAT[cluster] != 0x0FFFFFF7 && FAT[cluster] < 0x0FFFFFEF &&
			(FAT[cluster] & 0x0FFFFFFF) == 0)
		{
			free(FAT);
			free(fat_info);
			return (cluster);
		}
		cluster++;
	}
	free(FAT);
	free(fat_info);
	kprint("pas de cluster libre trouve\n");
	return (0);
}

/*
void    put_directory_entry(int attribute, uint32_t first_cluster,
	char *name, uint32_t Vcluster, t_partition *part, int disk_num)
{
    t_directory *entry;
	t_fat_info	*fat_info;
	uint32_t	*FAT;

	fat_info = get_FAT_info(*part, disk_num);
	if (!fat_info)
		return ;
    entry = allocate(sizeof(t_directory));
    if (!entry)
    {
		free(fat_info);
        return ;
    }
	FAT = load_ata(disk_num, fat_info->RsvdSecCnt + part->start_lba, fat_info->FATSz32);
	if (!FAT)
	{
		free(fat_info);
		free(entry);
		return ;
	}
    memset(entry, 0, sizeof(t_directory));
    entry->attributes = attribute;
    entry->first_cluster_high = first_cluster >> 16;
    entry->first_cluster_low = first_cluster & 0xFFFF;
    memcpy((char *)entry->name, name, 11);
	uint64_t pos = locate_free_cluster_offset(first_cluster, fat_info, part,
		FAT, disk_num);
	kput_number(pos);
	free(entry);
	free(FAT);
	free(fat_info);

}*/

int FAT32_create_file(char *path)
{

}