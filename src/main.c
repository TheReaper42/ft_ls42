#include "ft_ls.h"

int	main(int argc, char **argv)
{
	int		first_path;
	int		i;
	int		dir_count;
	t_opts	opts;

	ft_bzero(&opts, sizeof(t_opts));
	opts = parse_opts(argc, argv, &first_path);

	dir_count = count_dirs(argc, argv, first_path);

	if (dir_count == 0)
	{
		// Если директорий нет, проверяем текущую
		process_path(".", opts, 0);
		return 0;
	}

	i = first_path;
	while (i < argc)
	{
		if (argv[i][0] == '-')
		{
			i++;
			continue;
		}

		process_path(argv[i], opts, dir_count > 1);
		i++;
	}
	return 0;
}

