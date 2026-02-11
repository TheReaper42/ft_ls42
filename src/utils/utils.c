#include "ft_ls.h"

char	*join_path(char *dir, char *name)
{
	char	*path;
	size_t	len;

	len = ft_strlen(dir) + ft_strlen(name) + 2;
	path = malloc(len);
	if (!path)
		return (NULL);
	ft_strcpy(path, dir);
	if (dir[strlen(dir) - 1] != '/')
		ft_strcat(path, "/");
	ft_strcat(path, name);
	return (path);
}

int	ft_stricmp_dot(const char *a, const char *b)
{
	if (*a == '.') a++;
	if (*b == '.') b++;
	return ft_stricmp(a, b);
}

void	ft_print_aligned_int(int n, int width)
{
	int len = ft_num_len(n);
	for (int i = 0; i < width - len; i++)
		ft_putchar_fd(' ', 1);
	ft_putnbr_fd(n, 1);
}

int	count_dirs(int argc, char **argv, int first_path)
{
	int	count;
	int	i;

	count = 0;
	i = first_path;
	while (i < argc)
	{
		if (argv[i][0] != '-')
			count++;
		i++;
	}
	return (count);
}

int get_max_size_len(t_file *files)
{
    t_file *tmp = files;
    int max_len = 0;

    while (tmp)
    {
        int len = ft_num_len(tmp->stat.st_size);
        if (len > max_len)
            max_len = len;
        tmp = tmp->next;
    }
    return max_len;
}

int get_max_nlink_len(t_file *files, t_opts opts)
{
	int max = 0;
	t_file *tmp = files;
	while (tmp)
	{
		if (!opts.a && tmp->name[0] == '.')
		{
			tmp = tmp->next;
			continue;
		}
		int len = ft_num_len(tmp->stat.st_nlink);
		if (len > max)
			max = len;
		tmp = tmp->next;
	}
	return max;
}
