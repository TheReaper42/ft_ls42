#ifndef FT_LS_H
# define FT_LS_H

# define _DEFAULT_SOURCE
# include "../libft/libft.h"
# include <sys/types.h>
# include <sys/stat.h>
# include <sys/ioctl.h>
# include <dirent.h>
# include <unistd.h>
# include <pwd.h>
# include <grp.h>
# include <time.h>
# include <stdlib.h>
# include <errno.h>
# include <stdio.h>
# include <string.h>

/*
** ========================
** ====== STRUCTS ========
** ========================
*/

typedef struct s_opts
{
	int	l;
	int	R;
	int	a;
	int	r;
	int	t;
	int d;
	int u;
	int f;
	int g;
}	t_opts;

typedef struct s_file
{
	char			*name;
	char			*path;
	struct stat		stat;
	int				is_dir;
	struct s_file	*next;
}	t_file;

typedef struct s_dir
{
	char	*path;
	t_file	*files;
}	t_dir;

/*
** ========================
** ===== PROTOTYPES ======
** ========================
*/

/* options */
t_opts	parse_opts(int argc, char **argv, int *first_path);

/* directory */
void	process_path(char *path, t_opts opts, int show_name);
void	process_dir(char *path, t_opts opts, int show_name);
void	recurse_dirs(t_file *files, t_opts opts);
int		is_dot_dir(char *name);

/* files */
t_file	*file_new(char *name, char *path);
void	file_add(t_file **lst, t_file *new);
void	file_clear(t_file **lst);

/* sort */
void	sort_files(t_file **files, t_opts opts);

/* display */
void	display_single_file(t_file *f, t_opts opts);
void	display_small_file(t_file *f);
void	display_dir(char *path, t_file *files, t_opts opts);
int		get_total_blocks(t_file *files, t_opts opts);
void	display_long_file(t_file *f, t_opts opts, int max_size, int max_link);

/* utils */
char			*join_path(char *dir, char *name);
void			error_ls(char *path);
int				ft_stricmp_dot(const char *a, const char *b);
void			ft_print_aligned_int(int n, int width);
int				count_dirs(int argc, char **argv, int first_path);
int 			get_max_size_len(t_file *files);
int 			get_max_nlink_len(t_file *files, t_opts opts);

#endif
