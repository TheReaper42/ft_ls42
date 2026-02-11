#include "libft.h"

int	ft_stricmp(const char *a, const char *b)
{
	while (*a && *b)
	{
		char ca = ft_tolower(*a);
		char cb = ft_tolower(*b);
		if (ca != cb)
			return (ca - cb);
		a++;
		b++;
	}
	return (ft_tolower(*a) - ft_tolower(*b));
}