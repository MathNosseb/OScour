#include "output/vga.h"
#include "mem/mem.h"
#include "app/shell.h"
#include "app/banner.h"
#include "disque/disk.h"
#include "disque/fs/fat32.h"
#include "sys/interuptions/interuption.h"

/// @brief met les adresses des fonctions systèmes en mémoire
static void	put_fonctions(void)
{
	void	**table;

	table = (void **)FUNCTIONS_TABLE;
	*table = (void *)kprint;
}

void	kernel_main(void)
{
	init_entry();
	load_art();
	init_memory_info();
	t_partition *fat_part = create_fat32_partition(0);
	kput_number(find_free_cluster(fat_part, 0));
	free(fat_part);
	put_fonctions();
	shell_loop();
}
