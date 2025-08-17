/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achowdhu <achowdhu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 16:02:00 by achowdhu          #+#    #+#             */
/*   Updated: 2025/08/11 15:09:36 by achowdhu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	error(char *msg)
{
	perror(msg);
	exit(1);
}

void	exec_error(char **cmd, char *path)
{
	if (errno == ENOENT)
	{
		ft_putstr_fd("pipex: command not found: ", 2);
		ft_putendl_fd(cmd[0], 2);
		ft_free_array(cmd);
		free(path);
		exit(127);
	}
	else if (errno == EACCES)
	{
		ft_putstr_fd("pipex: permission denied: ", 2);
		ft_putendl_fd(cmd[0], 2);
		ft_free_array(cmd);
		free(path);
		exit(126);
	}
}

void	ft_free_array(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static char	*check_path(char **paths, char *cmd)
{
	char	*bin;
	char	*tmp;
	int		i;

	i = 0;
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i], "/");
		bin = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(bin, F_OK) == 0)
			return (bin);
		free(bin);
		i++;
	}
	return (NULL);
}

char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	char	*bin;
	int		i;

	i = 0;
	while (envp[i] && ft_strncmp(envp[i], "PATH=", 5) != 0)
		i++;
	if (!envp[i])
		return (ft_strdup(cmd));
	paths = ft_split(envp[i] + 5, ':');
	if (!paths)
		return (ft_strdup(cmd));
	bin = check_path(paths, cmd);
	ft_free_array(paths);
	if (bin)
		return (bin);
	return (ft_strdup(cmd));
}
