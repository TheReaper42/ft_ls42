#include "ft_ls.h"

t_file	*file_new(char *name, char *full_path)
{
	t_file	*file;

	file = malloc(sizeof(t_file));
	if (!file)
		return (NULL);
	file->name = ft_strdup(name);
	file->path = ft_strdup(full_path);
	if (!file->name || !file->path)
		return (free(file), NULL);
	if (lstat(file->path, &file->stat) == -1)
	{
		error_ls(file->path);
		return (free(file->name), free(file->path), free(file), NULL);
	}
	file->is_dir = S_ISDIR(file->stat.st_mode);
	file->next = NULL;
	return (file);
}

void	file_add(t_file **lst, t_file *new)
{
	t_file	*tmp;

	if (!new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	file_clear(t_file **lst)
{
	t_file	*tmp;

	while (*lst)
	{
		tmp = (*lst)->next;
		free((*lst)->name);
		free((*lst)->path);
		free(*lst);
		*lst = tmp;
	}
}
