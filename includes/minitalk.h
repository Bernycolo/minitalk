/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 17:10:39 by bconejo-          #+#    #+#             */
/*   Updated: 2026/04/17 18:37:30 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <stdlib.h>		// For malloc, free, exit
# include <unistd.h>		// For getpid, pause, sleep, usleep, write, 
# include <signal.h>		// For signal, sigemptyset, sigaddset,
				// sigaction, kill
# include "libft/libft.h"	// Personal library

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 102400
# endif

# ifndef TIME
#  define TIME 5
# endif

//				Client
void	ack_handler(int sig);
void	send_char(unsigned char c, int pid, volatile sig_atomic_t ack);
void	send_msg(char *str, int pid);
int		validate_pid(int pid);

//				Server
void	handler_byte(unsigned char *byte, int *bit, int *j,
			unsigned char *buffer);
void	sig_handler(int sign, siginfo_t *info, void *context);
int		init_signals(void);

#endif
