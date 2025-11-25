/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najlghar <najlghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 20:28:11 by najgharb          #+#    #+#             */
/*   Updated: 2025/11/06 18:55:11 by najlghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

// modo 1 = duplicar infd, modo 2 = duplicar outfd, modo != 2 = duplicar pipe

void	handle_redir(int pipefd[2], t_data data, int mode)
{
	if (mode == 1)
		dup2(data.infd, 0);
	else if (mode == 2)
		dup2(data.outfd, 1);
	else if (mode == 3)
		dup2(pipefd[0], 0);
	if (mode < 2)
		dup2(pipefd[1], 1);
	if (mode == 1)
		close(data.infd);
	if (mode == 2)
		close(data.outfd);
	close(pipefd[0]);
	close(pipefd[1]);
}

int	child_process(t_data data, char *cmd, int mode)
{
	int		pipefd[2];
	pid_t	child_pid;
	char	**cmdlst;
	char	*rout;

	if (pipe(pipefd) == -1)
		return (perror("pipe"), -1);
	child_pid = fork();
	if (child_pid == -1)
		return (perror("fork"), -1);
	if (child_pid == 0)
	{
		cmdlst = ft_split(cmd, ' ');
		rout = get_path(data.path, cmdlst[0]);
		if (rout == NULL)
			exit(EXIT_FAILURE);
		handle_redir(pipefd, data, mode);
		execve(rout, cmdlst, data.envp);
		return (perror("execve"), exit(EXIT_FAILURE), 0);
	}
	else
		handle_redir(pipefd, data, 3);
	return (child_pid);
}

int	create_here_doc(char *l)
{
	int		pipefd[2];
	char	*line;

	if (pipe(pipefd) == -1)
		return (perror("pipe"), -1);
	line = get_next_line(0);
	while (line)
	{
		if (line[0] != '\n' && !ft_strncmp(line, l, ft_strlen(line) - 1))
			break ;
		write(pipefd[1], line, ft_strlen(line));
		free(line);
		line = get_next_line(0);
	}
	free(line);
	line = NULL;
	close(pipefd[1]);
	return (pipefd[0]);
}

void	main_loop(t_data data, char **av, int ac)
{
	pid_t	arr[99];
	int		i;

	i = data.start;
	while (i < (ac - 1))
	{
		if (i == data.start)
			arr[i - data.start] = child_process(data, av[i], 1);
		else if (i + 2 == ac)
			arr[i - data.start] = child_process(data, av[i], 2);
		else
			arr[i - data.start] = child_process(data, av[i], 0);
		i++;
	}
	i = i - (data.start + 1);
	while (i >= 0)
		waitpid(arr[i--], NULL, 0);
}

int	main(int ac, char **av, char **envp)
{
	int		i;
	t_data	data;

	if (ac < 5 && display_msg(USAGE_MSG, 1))
		return (-1);
	set_io_redir(av, ac, &data);
	data.envp = envp;
	if (data.infd == -1 || data.outfd == -1)
		return (perror("open"), -1);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH", 4) == 0)
			break ;
		i++;
	}
	data.path = ft_split(&envp[i][5], ':');
	if (data.path == NULL)
		return (-1);
	main_loop(data, av, ac);
	ft_freeall(data);
	return (0);
}
	// ------------------- PATH -------------------------
	// int	i = 0;
	// while (envp[i])
	// {
	// 	if (ft_strncmp(envp[i], "PATH", 4) == 0)
	// 		break;
	// 	i++;
	// }
	// printf("%s\n", envp[i]);

	// ------------------- EXECVE -------------------------

	// pid_t	child_pid;
	// char	*cmd_args[3] = {"ls", "-la", NULL};

	// child_pid = fork();
	// if (child_pid == 0)
	// {
	// 	if (execve("/usr/binn/ls", cmd_args, envp) == -1)
	// 	{
	// 		perror("execve");
	// 		exit(EXIT_FAILURE);
	// 	}
	// }
	// else
	// 	wait(NULL);
	// printf("Hello from the parent %d\n", child_pid);

	// ------------------- PIPE -------------------------

	// int	pipefd[2];
	// char	buffer[14];

	// if (pipe(pipefd) == -1)
	// {
	// 	perror("pipe");
	// 	return -1;
	// }

	// write(pipefd[1], "Hola que tal\n", 13);
	// //close(pipefd[1]);
	// if (read(pipefd[0], buffer, 14) == -1)
	// {
	// 	perror("read");
	// 	return (-1);
	// }
	// //close(pipefd[0]);
	// printf("%s", buffer);

	// ------------------- OPEN -------------------------

	// int	fd = open("nay.txt", O_RDWR | O_CREAT, 00777);
	// int	new_fd = dup(fd);

	// if (fd == -1)
	// {
	// 	perror("open");
	// 	return -1;
	// }
	// write(fd, "Hola Mundo\n", 11);
	// close(fd);
	// write(new_fd, "chao Mundo", 10);
	// close(new_fd);
	// return (0);
