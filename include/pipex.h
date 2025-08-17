/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achowdhu <achowdhu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:51:20 by achowdhu          #+#    #+#             */
/*   Updated: 2025/08/11 14:58:25 by achowdhu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdio.h>
# include <errno.h>
# include "libft.h"

void	error(char *msg);
void	exec_error(char **cmd, char *path);
void	ft_free_array(char **arr);
void	execute(char *cmd_str, char **envp);
char	*find_path(char *cmd, char **envp);

#endif
