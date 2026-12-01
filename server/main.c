/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irraheri <irraheri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 12:41:16 by irraheri          #+#    #+#             */
/*   Updated: 2026/11/23 06:48:52 by irraheri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/parser.h"
#include "execution/execution.h"
#include "main_utils.h"
#include "tools/tools.h"
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

t_data		g_data = {0};

static void	handle_shutdown(int sig)
{
	(void)sig;
	log_date();
	ft_printf("WARNING: shutdown...\n");
	pthread_mutex_lock(&g_data.trafic);
	close(g_data.server.server_fd);
	free_data(g_data.world, g_data.buffer, true);
	pthread_mutex_unlock(&g_data.trafic);
	exit(0);
}

static void	server_act(t_signal *rec, int client_fd)
{
	int	i;

	i = 0;
	ft_send(client_fd, rec->message, g_data.world, 0);
	while (i < rec->players_0.len)
	{
		ft_send(atoi(rec->players_0.ids[i]), rec->messages_0,
			g_data.world, 0);
		i++;
	}
	i = 0;
	while (i < rec->players_1.len)
	{
		ft_send(atoi(rec->players_1.ids[i]), rec->messages_1,
			g_data.world, 0);
		i++;
	}
	memset(rec->message, 0, sizeof(rec->message));
	rec->players_0.len = 0;
	rec->players_1.len = 0;
}

static void	*client_host(void *arg)
{
	t_client	cli;

	f_protect_(&cli, arg);
	while (1)
	{
		memset(cli.buf, 0, sizeof(cli.buf));
		if (recv(cli.id, cli.buf, BUFFER_SIZE, 0) <= 0)
		{
			safe_lock(cli, &g_data);
			break ;
		}
		cli.buf[strlen(cli.buf) - 1] = '\0';
		pthread_mutex_lock(&g_data.trafic);
		recv_f(cli, &g_data);
		cli.rec = val_exec(cli.id, cli.buf, g_data.world);
		server_act(&cli.rec, cli.id);
		if (!player_in(cli.id, *g_data.world))
		{
			pthread_mutex_unlock(&g_data.trafic);
			break ;
		}
		pthread_mutex_unlock(&g_data.trafic);
	}
	return (close(cli.id), NULL);
}

static void	server_routine(void)
{
	t_server_routine	rout;
	int					fd;

	rout.addr_len = sizeof(rout.client_addr);
	fd = f_accept(&g_data, &rout);
	if (rout.client_fd < 0)
		return ;
	pthread_mutex_lock(&g_data.trafic);
	inet_ntop(AF_INET, &rout.client_addr.sin_addr, rout.client_ip,
		sizeof(rout.client_ip));
	if (add_player(rout.client_fd, rout.client_ip, g_data.world) == 0)
	{
		ft_send(rout.client_fd, "ERROR: ERR 900 CONNECTION_FAILED\n",
			g_data.world, 0);
		pthread_mutex_unlock(&g_data.trafic);
		return ;
	}
	ft_send(rout.client_fd, "OK hello proto=1\n", g_data.world, 0);
	pthread_mutex_unlock(&g_data.trafic);
	log_date();
	ft_printf("INFO: CONNECTION PLAYER %d (%s)\n", player_id(
			rout.client_fd, *g_data.world), rout.client_ip);
	pthread_create(&rout.client_mess_rec, NULL,
		client_host, (void *)(intptr_t)fd);
	pthread_detach(rout.client_mess_rec);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		return (ft_printf("ERROR: run with %s <world.json>\n", argv[0]), 1);
	g_data.buffer = get_buffer(argv[1], get_buffer_size(argv[1]));
	g_data.world = (t_world *)calloc(1, sizeof(t_world));
	if (!init_world_data(g_data.world, g_data.buffer))
		return (free_data(g_data.world, g_data.buffer, false), 1);
	log_date();
	pthread_mutex_init(&g_data.trafic, NULL);
	ft_printf("INFO: Server IP address ");
	print_ip_addr();
	define_server_property(&g_data.server);
	if (setsockopt(g_data.server.server_fd, SOL_SOCKET, SO_REUSEADDR,
			&(int){1}, sizeof(int)) < 0)
		return (ft_printf("ERROR %d: setsockopt failed\n", errno), 1);
	signal(SIGINT, handle_shutdown);
	signal(SIGTERM, handle_shutdown);
	if (bind(g_data.server.server_fd, (t_sock *)&(g_data.server.address),
			sizeof(g_data.server.address)) < 0)
		return (ft_printf("ERROR %d: socket currently in use\n", errno), 1);
	listen(g_data.server.server_fd, 128);
	log_date();
	ft_printf("INFO: Server is initialized\n");
	while (1)
		server_routine();
	return (free_data(g_data.world, g_data.buffer, true), 0);
}
