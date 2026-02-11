#include "ft_ls.h"

void	display_single_file(t_file *f, t_opts opts)
{
	if (opts.l || opts.g)
	{
		int len = ft_num_len(f->stat.st_size);
		int link = ft_num_len(f->stat.st_nlink);
		display_long_file(f, opts, len, link);
	}
	else
	{
		display_small_file(f);
		write(1, "\n", 1);
	}
}


void display_small_file(t_file *f)
{
	int mode = f->stat.st_mode;

	// Directories
	if (f->is_dir)
	{
		if ((mode & S_IWOTH) && !(mode & S_ISVTX))        // 777, world-writable, no sticky
			write(1, "\033[34;102m", 9);               // blue on light-green
		else if ((mode & S_IWOTH) && (mode & S_ISVTX))   // 1777, sticky + writable
			write(1, "\033[30;102m", 9);               // black on light-green
		else
			write(1, "\033[1;34m", 7);                    // bold blue
	}
	// Symbolic links
	else if (S_ISLNK(mode))
		write(1, "\033[1;36m", 7);                        // bold cyan
	// Sockets
	else if (S_ISSOCK(mode))
		write(1, "\033[1;35m", 7);
	// Executable
	else if (mode & (S_IXUSR | S_IXGRP | S_IXOTH))
		write(1, "\033[1;32m", 7);                        // bold green
	// FIFO
	else if (S_ISFIFO(mode))
		write(1, "\033[33m", 5);                          // yellow
	// Archive (e.g., .tar, .zip)
	else if (strstr(f->name, ".tar") || strstr(f->name, ".zip") || strstr(f->name, ".gz"))
		write(1, "\033[1;31m", 7);                        // bold red
	// Anything else
	else
		write(1, "\033[0m", 4);                           // default (white)

	write(1, f->name, ft_strlen(f->name));
	write(1, "\033[0m", 4);                               // reset
}

void display_dir(char *path, t_file *files, t_opts opts)
{
	t_file *tmp;
	int count = 0;

	tmp = files;
	while (tmp)
	{
		if (!opts.a && tmp->name[0] == '.')
		{
			tmp = tmp->next;
			continue;
		}
		count++;
		tmp = tmp->next;
	}

	if (opts.R)
	{
		write(1, "\n", 1);
		write(1, path, ft_strlen(path));
		write(1, ":\n", 2);
	}

	if (count == 0)
		return;

	if (opts.l || opts.g)
	{
		int total = get_total_blocks(files, opts);
		ft_printf("total %d\n", total);

		int max_size = get_max_size_len(files);
		int max_link = get_max_nlink_len(files, opts);

		tmp = files;
		while (tmp)
		{
			if (!opts.a && tmp->name[0] == '.')
			{
				tmp = tmp->next;
				continue;
			}
			display_long_file(tmp, opts, max_size, max_link);
			tmp = tmp->next;
		}
		return;
	}

	t_file **arr = malloc(sizeof(t_file*) * count);
	if (!arr)
		return;

	tmp = files;
	int idx = 0;
	while (tmp)
	{
		if (!opts.a && tmp->name[0] == '.')
		{
			tmp = tmp->next;
			continue;
		}
		arr[idx++] = tmp;
		tmp = tmp->next;
	}

	struct winsize w;
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
	int term_width = w.ws_col;

	int total_len = 0;
	for (int i = 0; i < count; i++)
		total_len += ft_strlen(arr[i]->name) + 2;

	if (total_len <= term_width)
	{
		for (int i = 0; i < count; i++)
		{
			display_small_file(arr[i]);
			if (i != count - 1)
				write(1, "  ", 2);
		}
		write(1, "\n", 1);
	}
	else
	{
		int cols = 1;
		int *col_widths;

		for (cols = count; cols >= 1; cols--)
		{
			int rows = (count + cols - 1) / cols;
			col_widths = malloc(sizeof(int) * cols);
			if (!col_widths)
				return;

			for (int c = 0; c < cols; c++)
			{
				col_widths[c] = 0;
				for (int r = 0; r < rows; r++)
				{
					int i = c * rows + r;
					if (i >= count)
						break;
					int len = ft_strlen(arr[i]->name);
					if (len > col_widths[c])
						col_widths[c] = len;
				}
			}

			int line_width = 0;
			for (int c = 0; c < cols; c++)
				line_width += col_widths[c] + 2;

			free(col_widths);
			if (line_width - 2 <= term_width)
				break;
		}

		int rows = (count + cols - 1) / cols;
		col_widths = malloc(sizeof(int) * cols);
		if (!col_widths)
			return;

		for (int c = 0; c < cols; c++)
		{
			col_widths[c] = 0;
			for (int r = 0; r < rows; r++)
			{
				int i = c * rows + r;
				if (i >= count)
					break;
				int len = ft_strlen(arr[i]->name);
				if (len > col_widths[c])
					col_widths[c] = len;
			}
		}

		for (int r = 0; r < rows; r++)
		{
			for (int c = 0; c < cols; c++)
			{
				int i = c * rows + r;
				if (i >= count)
					continue;

				display_small_file(arr[i]);

				int padding = col_widths[c] - ft_strlen(arr[i]->name) + 2;
				for (int p = 0; p < padding; p++)
					write(1, " ", 1);
			}
			write(1, "\n", 1);
		}

		free(col_widths);
	}

	free(arr);
}
