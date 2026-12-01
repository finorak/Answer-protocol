/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: irraheri <irraheri@student.42antananari    +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2026/10/15 10:34:58 by irraheri          #+#    #+#             */
/*   Updated: 2026/10/15 10:34:58 by irraheri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_UTILS_H
# define MAIN_UTILS_H

# include <pthread.h>
# include <sys/socket.h>
# include <unistd.h>
# include "../ft_printf/ft_printf.h"

# define PORT 8080
# define CONN_FAIL "ERR 900 CONNECTION_FAILED\n"
# define CONN_SUC "OK hello proto=1\n"
# include "execution/execution.h"
# include "tools/tools.h"
# include "validation/validation.h"

typedef struct s_data
{
	t_socket_property	server;
	char				*buffer;
	t_world				*world;
	pthread_mutex_t		trafic;
}				t_data;

typedef struct s_client
{
	int			id;
	char		buf[BUFFER_SIZE];
	t_signal	rec;
}				t_client;

typedef struct s_cli_utils
{
	char		*ip;
	int			fd;
}				t_cli_utils;

typedef struct s_server_routine
{
	pthread_t			client_mess_rec;
	int					client_fd;
	char				client_ip[INET_ADDRSTRLEN];
	struct sockaddr_in	client_addr;
	socklen_t			addr_len;
}				t_server_routine;

typedef struct sockaddr	t_sock;

void		log_date(void);
void		define_server_property(t_socket_property *server_property);
void		print_ip_addr(void);
int			player_id(int client_fd, t_world world);

t_signal	val_exec(int client_fd, char *buf, t_world *world);
int			f_accept(t_data *data, t_server_routine *rout);
void		f_protect_(t_client *cli, void *arg);

// helper for group as the 25 lines suck
void		cpy(t_signal *result, t_command test);

void		safe_lock(t_client cli, t_data *g_data);
void		recv_f(t_client cli, t_data *g_data);
void		ft_send(int sock, const char *buffer, t_world *world, int sign);

#endif
