#include "partitions.h"

void	put_partitions(t_partition *part)
{
	int	i;

	i = 0;
	if (!part)
		return ;
	kprint("partitions : ");
	while (i < 4)
	{
		if ((part[i]).partition_type)
		{
			put_size((part[i]).sec_count * 512);
			if (part[i].partition_type == 0x0C)
				kprint(" FAT32");
			else
				kprint(" RAW");
			kprint(", ");
		}
		i++;
	}
}

t_partition	*get_partitions(int disk_num)
{
	t_partition	*part;
	uint8_t				*adr;
	int					i;

	adr = load_ata(0, disk_num, 1);
	if (!adr)
		return (NULL);
	part = allocate(4 * sizeof(t_partition));
	if (!part)
	{
		free(adr);
		return (NULL);
	}
	i = 0;
	while (i < 4 * sizeof(t_partition))
	{
		((uint8_t *)part)[i] = adr[446 + i];
		i++;
	}
	free(adr);
	return (part);
}

t_partition *create_partition(int disk_num, uint32_t start_lba, uint32_t sec_count, int part_number)
{
	t_partition *part;
	
	if (part_number < 0 && part_number > 3)
		return (NULL);
	part = allocate(sizeof(t_partition));
	if (!part)
		return (NULL);
	//0x80 = bootable, 0x00 = non bootable
	part->flag = 0x00;
	part->start_high_chs = 0xFF;
	part->start_low_chs = 0xFF;
	part->partition_type = 0x0C;//FAT32
	part->end_high_chs = 0xFF;
	part->end_low_chs = 0xFF;
	part->start_lba = start_lba;
	part->sec_count = sec_count;
	write_ata_at(disk_num, 446 + part_number * sizeof(t_partition), (uint8_t *)part, sizeof(t_partition));
	return (part);
}