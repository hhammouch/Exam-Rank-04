/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   picoshell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 16:03:49 by hhammouc          #+#    #+#             */
/*   Updated: 2025/09/17 16:03:50 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>


int    picoshell(char **cmds[])
{
	int i = 0;
	int prv_fd = -1;
	int fd[2];
	pid_t pid;
	int status;
	int reval = 0;

	while(cmds[i])
	{
		if (cmds[i + 1] && pipe(fd))
			return(1);
		pid = fork();
		if(pid == -1)
		{
			if (cmds[i + 1])
			{
				close(fd[0]);
				close(fd[1]);
			}
			return(1);
		}
		if (pid == 0)
		{
			if (prv_fd != -1)
			{
				if (dup2(prv_fd, 0) == -1)
					exit(1);
				close(prv_fd);
			}
			if(cmds[i + 1])
			{
				close(fd[0]);
				if (dup2(fd[1], 1) == -1)
					exit(1);
				close(fd[1]);
			}
			execvp(cmds[i][0], cmds[i]);
			exit(1);
		}
		if(prv_fd != -1)
			close(prv_fd);
		if (cmds[i + 1])
		{
			close(fd[1]);
			prv_fd = fd[0];
		}
		i++;
	}
	while (wait(&status) != -1)
	{
		if(WIFEXITED(status) && WEXITSTATUS(status) != 0)
			reval = 1;
	}
	return reval;
}
// #include <stdio.h>

// int main()
// {
//     char *c1[] = {"ls", NULL};
//     char *c2[] = {"wc", "-l", NULL};
//     char *c3[] = {"grep", "10", NULL};
//     char **cmds[] = {c1, c2, NULL};
//     printf("<%d>\n", picoshell(cmds));
// }