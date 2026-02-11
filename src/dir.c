#include "ft_ls.h"

void display_dir_name(t_file *f)
{
	if (f->is_dir)
		write(1, "\033[1;34m", 7);

	write(1, f->name, ft_strlen(f->name));
	write(1, "\033[0m", 4); 
	write(1, "\n", 1);
}

void process_path(char *path, t_opts opts, int show_name)
{
	t_file *f;

	f = file_new(path, path);
	if (!f)
		return ;

	if (opts.d)
	{
        if (opts.l)
        {
            int max_size = get_max_size_len(f);
		    int max_link = get_max_nlink_len(f, opts);
            display_long_file(f, opts, max_size, max_link);
        }
        else display_dir_name(f);
		file_clear(&f);
		return;
	}

	if (!f->is_dir)
	{
		display_single_file(f, opts);
		file_clear(&f);
		return;
	}

	file_clear(&f);
	process_dir(path, opts, show_name);
}



void	process_dir(char *path, t_opts opts, int show_name)
{
	DIR				*dir;
	struct dirent	*entry;
	t_file			*files;

	if (show_name && !opts.R)
	{
		ft_putstr(path);
		ft_putstr(":\n");
	}

	dir = opendir(path);
	if (!dir)
	{
		error_ls(path);
		return ;
	}
	files = NULL;
	while ((entry = readdir(dir)))
		{
			if (!opts.a && entry->d_name[0] == '.')
				continue ;
		
			char *full = join_path(path, entry->d_name);
			t_file *f = file_new(entry->d_name, full);
			free(full);
			file_add(&files, f);
		}
	closedir(dir);
	
	if (!opts.f)
		sort_files(&files, opts);

	display_dir(path, files, opts);
	if (opts.R)
		recurse_dirs(files, opts);
	file_clear(&files);

	if (show_name && !opts.R)
		write(1, "\n", 1);
}

void recurse_dirs(t_file *files, t_opts opts)
{
    while (files)
    {
        if (files->is_dir && !is_dot_dir(files->name) && (opts.a || files->name[0] != '.'))
            process_dir(files->path, opts, 1);
        files = files->next;
    }
}

int	is_dot_dir(char *name)
{
	if (!strcmp(name, ".") || !strcmp(name, ".."))
		return (1);
	return (0);
}
