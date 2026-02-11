#include "ft_ls.h"

int	get_total_blocks(t_file *files, t_opts opts)
{
	int	total = 0;

	while (files)
	{
		if (!opts.a && files->name[0] == '.')
		{
			files = files->next;
			continue;
		}
		total += (int)files->stat.st_blocks;
		files = files->next;
	}
	return (total / 2);
}


static void	print_permissions(mode_t mode)
{
	char p[11];

	p[0] = S_ISDIR(mode) ? 'd' :
	       S_ISLNK(mode) ? 'l' :
	       S_ISCHR(mode) ? 'c' :
	       S_ISBLK(mode) ? 'b' :
	       S_ISFIFO(mode) ? 'p' :
	       S_ISSOCK(mode) ? 's' : '-';

	p[1] = (mode & S_IRUSR) ? 'r' : '-';
	p[2] = (mode & S_IWUSR) ? 'w' : '-';
	p[3] = (mode & S_IXUSR) ? 'x' : '-';
	p[4] = (mode & S_IRGRP) ? 'r' : '-';
	p[5] = (mode & S_IWGRP) ? 'w' : '-';
	p[6] = (mode & S_IXGRP) ? 'x' : '-';
	p[7] = (mode & S_IROTH) ? 'r' : '-';
	p[8] = (mode & S_IWOTH) ? 'w' : '-';
	p[9] = (mode & S_IXOTH) ? 'x' : '-';
	p[10] = '\0';

	write(1, p, 10);
	write(1, " ", 1);
}

static void	print_time(time_t t)
{
	char *s = ctime(&t);

	write(1, s + 4, 12);
	write(1, " ", 1);
}

void	display_long_file(t_file *f, t_opts opts, int max_size, int max_link)
{
	struct passwd	*pw;
	struct group	*gr;

	print_permissions(f->stat.st_mode);

	ft_print_aligned_int((int)f->stat.st_nlink, max_link);
	write(1, " ", 1);

	pw = getpwuid(f->stat.st_uid);
	gr = getgrgid(f->stat.st_gid);

	if (!opts.g)
	{
		if (pw)
			ft_printf("%s ", pw->pw_name);
		else
			ft_printf("%d ", f->stat.st_uid);
	}

	if (gr)
		ft_printf("%s ", gr->gr_name);
	else
		ft_printf("%d ", f->stat.st_gid);

	ft_print_aligned_int((int)f->stat.st_size, max_size);
	write(1, " ", 1);

	print_time(f->stat.st_mtime);

	display_small_file(f);

	if (S_ISLNK(f->stat.st_mode))
	{
		char buf[1024];
		ssize_t len = readlink(f->path, buf, 1023);
		if (len > 0)
		{
			buf[len] = '\0';
			write(1, " -> ", 4);
			write(1, buf, len);
		}
	}

	write(1, "\n", 1);
}
