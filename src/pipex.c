/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achowdhu <achowdhu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 14:34:34 by achowdhu          #+#    #+#             */
/*   Updated: 2025/08/11 15:48:09 by achowdhu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	input_process(char **argv, char **envp, int *fd)
{
	int	infile;

	if (!argv[2] || argv[2][0] == '\0')
		error("empty command1");
	infile = open(argv[1], O_RDONLY);
	if (infile == -1)
		error("infile");
	if (dup2(infile, STDIN_FILENO) == -1)
		error("dup2 infile");
	if (dup2(fd[1], STDOUT_FILENO) == -1)
		error("dup2 pipe write");
	close(fd[0]);
	close(fd[1]);
	close(infile);
	execute(argv[2], envp);
}

static void	output_process(char **argv, char **envp, int *fd)
{
	int	outfile;

	if (!argv[3] || argv[3][0] == '\0')
		error("empty command2");
	outfile = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile == -1)
		error("outfile");
	if (dup2(fd[0], STDIN_FILENO) == -1)
		error("dup2 pipe read");
	if (dup2(outfile, STDOUT_FILENO) == -1)
		error("dup2 outfile");
	close(fd[0]);
	close(fd[1]);
	close(outfile);
	execute(argv[3], envp);
}

void	execute(char *cmd_str, char **envp)
{
	char	**cmd;
	char	*path;

	cmd = ft_split(cmd_str, ' ');
	if (!cmd)
		error("malloc");
	path = find_path(cmd[0], envp);
	if (!path)
	{
		ft_free_array(cmd);
		error("malloc");
	}
	execve(path, cmd, envp);
	exec_error(cmd, path);
	ft_free_array(cmd);
	free(path);
	error("execve");
}

static int	run_pipex(char **argv, char **envp)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (pipe(fd) == -1)
		error("pipe");
	pid1 = fork();
	if (pid1 == -1)
		error("fork");
	if (pid1 == 0)
		input_process(argv, envp, fd);
	pid2 = fork();
	if (pid2 == -1)
		error("fork");
	if (pid2 == 0)
		output_process(argv, envp, fd);
	close(fd[0]);
	close(fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

int	main(int argc, char **argv, char **envp)
{
	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex <infile> <cmd1> <cmd2> <outfile>\n", 2);
		return (1);
	}
	return (run_pipex(argv, envp));
}
