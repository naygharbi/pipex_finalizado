/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najlghar <najlghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 11:22:43 by najlghar          #+#    #+#             */
/*   Updated: 2025/11/06 18:35:46 by najlghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *temp)
{
	int		n;
	char	*line;

	n = 0;
	if (!temp || !temp[0])
		return (NULL);
	while (temp[n] != '\0' && temp[n] != '\n')
		n++;
	if (temp[n] == '\n')
		n++;
	line = malloc(n + 1);
	if (!line)
		return (NULL);
	n = 0;
	while (temp[n] != '\0' && temp[n] != '\n')
	{
		line[n] = temp[n];
		n++;
	}
	line[n] = temp[n];
	if (line[n] == '\n')
		line[n + 1] = '\0';
	return (line);
}

char	*delete_line(char *temp, int n)
{
	int		index;
	char	*new_temp;

	index = 0;
	if (!temp || !temp[0])
	{
		free(temp);
		return (NULL);
	}
	while (temp[n + index] != '\0')
		index++;
	new_temp = malloc(index + 1);
	if (!new_temp)
		return (free(temp), NULL);
	index = 0;
	while (temp[n + index] != '\0')
	{
		new_temp[index] = temp[n + index];
		index++;
	}
	new_temp[index] = '\0';
	return (free(temp), new_temp);
}

char	*ft_strchr_gnl(const char *string, int c)
{
	int	i;

	i = 0;
	if (!string)
		return (NULL);
	while (string[i] != '\0')
	{
		if (string[i] == (unsigned char)c)
			return ((char *)(string + i));
		i++;
	}
	if (string[i] == (unsigned char)c)
		return ((char *)(string + i));
	return (NULL);
}

char	*ft_strjoin_gnl(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*s;

	i = ft_strlen_gnl(s1);
	j = ft_strlen_gnl(s2);
	s = (char *) malloc(i + j + 1);
	if (s == NULL)
		return (free(s1), NULL);
	i = 0;
	j = 0;
	while (s1 != NULL && s1[i])
	{
		s[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		s[i + j] = s2[j];
		j++;
	}
	s[i + j] = '\0';
	free(s1);
	return (s);
}

int	ft_strlen_gnl(char *s)
{
	int	cont;

	if (s == NULL)
	{
		return (0);
	}
	cont = 0;
	while (*s != '\0')
	{
		s++;
		cont++;
	}
	return (cont);
}
