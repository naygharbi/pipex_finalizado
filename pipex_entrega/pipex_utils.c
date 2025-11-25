/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najgharb <najgharb@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 11:20:03 by najgharb          #+#    #+#             */
/*   Updated: 2025/09/18 17:38:25 by najgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*get_path(char **path, char *cmd)
{
	int		i;
	char	*tmp;
	char	*rout;

	i = 0;
	while (path[i])
	{
		tmp = ft_strjoin(path[i], "/");
		if (tmp == NULL)
			return (NULL);
		rout = ft_strjoin(tmp, cmd);
		if (rout == NULL)
			return (NULL);
		free(tmp);
		if (access(rout, X_OK) == 0)
			return (rout);
		free(rout);
		i++;
	}
	return (NULL);
}

void	ft_freeall(t_data data)
{
	int	counter;

	counter = 0;
	while (data.path[counter])
		free(data.path[counter++]);
	free(data.path);
	close (data.infd);
	close (data.outfd);
}

int	display_msg(char *msg, int mode)
{
	if (mode == 2)
		perror(msg);
	else
		ft_putstr_fd(msg, 1);
	return (1);
}

void	set_io_redir(char **av, int ac, t_data *data)
{
	if (ac > 5
		&& ft_strncmp(av[1], "here_doc", ft_strlen(av[1])) == 0)
	{
		data->infd = create_here_doc(av[2]);
		data->outfd = open(av[ac - 1], O_RDWR | O_CREAT | O_APPEND, 00777);
		data->start = 3;
	}
	else
	{
		data->infd = open(av[1], O_RDONLY);
		data->outfd = open(av[ac - 1], O_RDWR | O_CREAT | O_TRUNC, 00777);
		data->start = 2;
	}
}
