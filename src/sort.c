#include "ft_ls.h"

static int cmp_alpha(t_file *a, t_file *b, t_opts opts)
{
    (void)opts;

    char *s1 = a->name;
    char *s2 = b->name;

    while (*s1 && *s2)
    {
        char c1 = ft_tolower((unsigned char)*s1);
        char c2 = ft_tolower((unsigned char)*s2);

        if (c1 != c2)
            return c1 - c2;

        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

static int	cmp_time(t_file *a, t_file *b, t_opts opts)
{
	if (opts.u)
	{
		if (a->stat.st_atime == b->stat.st_atime)
			return ft_strcmp(a->name, b->name);
		return b->stat.st_atime - a->stat.st_atime;
	}
	else
	{
		if (a->stat.st_mtime == b->stat.st_mtime)
			return cmp_alpha(a, b, opts);
		return (b->stat.st_mtime - a->stat.st_mtime);
	}
}

static void	swap_files(t_file *a, t_file *b)
{
	struct stat	tmp_stat;
	char			*tmp_name;
	char			*tmp_path;
	int				tmp_is_dir;

	tmp_stat = a->stat;
	a->stat = b->stat;
	b->stat = tmp_stat;

	tmp_name = a->name;
	a->name = b->name;
	b->name = tmp_name;

	tmp_path = a->path;
	a->path = b->path;
	b->path = tmp_path;

	tmp_is_dir = a->is_dir;
	a->is_dir = b->is_dir;
	b->is_dir = tmp_is_dir;
}

static void	reverse_list(t_file **lst)
{
	t_file	*prev;
	t_file	*cur;
	t_file	*next;

	prev = NULL;
	cur = *lst;
	while (cur)
	{
		next = cur->next;
		cur->next = prev;
		prev = cur;
		cur = next;
	}
	*lst = prev;
}

static void	bubble_sort(t_file *lst, int (*cmp)(t_file *, t_file *, t_opts), t_opts opts)
{
	int		swapped;
	t_file	*cur;

	if (!lst)
		return ;
	swapped = 1;
	while (swapped)
	{
		swapped = 0;
		cur = lst;
		while (cur->next)
		{
			if (cmp(cur, cur->next, opts) > 0)
			{
				swap_files(cur, cur->next);
				swapped = 1;
			}
			cur = cur->next;
		}
	}
}

void sort_files(t_file **files, t_opts opts)
{
	int (*cmp)(t_file *, t_file *, t_opts);

	if (opts.t)
		cmp = cmp_time;
	else
		cmp = cmp_alpha;

	bubble_sort(*files, cmp, opts);

	if (opts.r)
		reverse_list(files);
}