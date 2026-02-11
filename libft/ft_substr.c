/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dzolotuk <dzolotuk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/07 10:18:32 by dzolotuk          #+#    #+#             */
/*   Updated: 2023/11/13 15:00:14 by dzolotuk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*size_creator(char const *s, unsigned int start, size_t	len)
{
	size_t	slen;
	char	*str;

	slen = ft_strlen(s);
	if (slen < start)
		str = (char *)malloc(sizeof(*s) * 1);
	else if (slen < len)
		str = (char *)malloc(sizeof(*s) * (slen + 1));
	else if (slen > len)
		str = (char *)malloc(sizeof(*s) * (len + 1));
	else
		str = (char *)malloc(sizeof(*s) * ((len - start) + 1));
	if (!str)
		return (NULL);
	return (str);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	j;
	char	*str;

	str = size_creator(s, start, len);
	if (!str)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i])
	{
		if (i >= start && j < len)
		{
			str[j] = s[i];
			j++;
		}
		i++;
	}
	str[j] = 0;
	return (str);
}
