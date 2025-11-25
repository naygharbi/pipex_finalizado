/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: najlghar <najlghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 11:20:25 by najlghar          #+#    #+#             */
/*   Updated: 2025/11/06 18:01:13 by najlghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 50
# endif

# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>

char	*ft_strchr_gnl(const char *string, int c);
char	*get_next_line(int fd);
char	*extract_line(char *temp);
char	*delete_line(char *temp, int n);
char	*ft_strjoin_gnl(char *temp, char *buffer);
int		ft_strlen_gnl(char *temp);

#endif
