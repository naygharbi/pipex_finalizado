/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najlghar <najlghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 20:24:22 by najgharb          #+#    #+#             */
/*   Updated: 2025/11/06 18:55:17 by najlghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <sys/types.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <unistd.h>
# include <errno.h>
# include <stdio.h>
# include <stdlib.h>
# include "libft/libft.h"
# ifndef USAGE_MSG
#  define USAGE_MSG "Usage: ./pipex infile cmd1 cmd2 [cmdn] outfile"
# endif

typedef struct s_data
{
	char	**path;
	int		infd;
	int		outfd;
	char	**envp;
	int		start;
}	t_data;

int		display_msg(char *msg, int mode);
void	set_io_redir(char **av, int ac, t_data *data);
void	ft_freeall(t_data data);
char	*get_path(char **path, char *cmd);
int		create_here_doc(char *l);

#endif