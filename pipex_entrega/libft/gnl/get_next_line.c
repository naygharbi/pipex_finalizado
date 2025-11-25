/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najlghar <najlghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 11:21:44 by najlghar          #+#    #+#             */
/*   Updated: 2025/11/06 18:32:33 by najlghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*get_temp(int fd, char *temp, char *buffer)
{
	ssize_t	byte_read;

	byte_read = 1;
	while (!ft_strchr_gnl(temp, '\n') && byte_read != 0)
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read == -1)
		{
			free(temp);
			return (NULL);
		}
		buffer[byte_read] = '\0';
		temp = ft_strjoin_gnl(temp, buffer);
		if (!temp)
			return (NULL);
	}
	return (temp);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*temp;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	temp = get_temp(fd, temp, buffer);
	if (!temp)
	{
		free(buffer);
		return (NULL);
	}
	line = extract_line(temp);
	temp = delete_line(temp, ft_strlen_gnl(line));
	free(buffer);
	if (!temp || !line || !temp[0])
	{
		free(line);
		free(temp);
		line = NULL;
		temp = NULL;
	}
	return (line);
}

/* int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	(void)argc;
	(void)argv;
	fd = open("fd.txt", O_RDONLY);
	
	line = get_next_line(fd);
	while(line){
		printf("%s\n", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
} */
