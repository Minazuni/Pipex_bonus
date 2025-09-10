/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   joinfree_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/09 17:01:54 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_strjoin_free(char *s1, char *s2)
{
	char	*result;
	size_t	len1;
	size_t	len2;

	len1 = ft_safe_strlen(s1);
	len2 = ft_safe_strlen(s2);
	result = ft_strjoin_alloc(len1, len2);
	if (!result)
	{
		if (s1)
			free(s1);
		return (NULL);
	}
	ft_strjoin_copy(result, s1, s2);
	if (s1)
		free(s1);
	return (result);
}

size_t	ft_safe_strlen(char *s)
{
	if (s)
		return (ft_strlen(s));
	return (0);
}

char	*ft_strjoin_alloc(size_t len1, size_t len2)
{
	char	*result;

	if (len1 == 0 && len2 == 0)
	{
		result = malloc(1);
		if (!result)
			return (NULL);
		result[0] = '\0';
		return (result);
	}
	result = malloc(sizeof(char) * (len1 + len2 + 1));
	return (result);
}

void	ft_strjoin_copy(char *result, char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;

	len1 = ft_safe_strlen(s1);
	len2 = ft_safe_strlen(s2);
	if (s1)
		ft_memcpy(result, s1, len1);
	if (s2)
		ft_memcpy(result + len1, s2, len2);
	result[len1 + len2] = '\0';
}
