/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: irraheri <irraheri@student.42antananari    +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2026/10/15 10:28:19 by irraheri          #+#    #+#             */
/*   Updated: 2026/10/15 10:28:19 by irraheri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include "../main_utils.h"

void	mess(t_world *world)
{
	t_player	player;
	int			i;
	char		mess[BUFFER_SIZE];
	char		temp[12];

	if (!world)
		return ;
	i = 0;
	strcpy(mess, "EVT STATS players=");
	sprintf(temp, "%d", world->players->len);
	strcat(mess, temp);
	strcat(mess, "\n");
	while (i < MAX_PLAYER)
	{
		player = world->players->players[i];
		if (player.fd != -1)
			ft_send(player.fd, mess, world, 0);
		i++;
	}
}

int	add_player(int client_fd, char *ip, t_world *world)
{
	int		i;
	char	client_fd_char[12];

	if (!world)
		return (0);
	i = 0;
	while (i < MAX_PLAYER)
	{
		if (world->players->players[i].status == 0)
		{
			strncpy(world->players->players[i].ip, ip, 16);
			world->players->players[i].fd = client_fd;
			world->players->players[i].status = 1;
			snprintf(client_fd_char, sizeof(client_fd_char), "%d", client_fd);
			world->players->len++;
			append_in(client_fd_char, &(world->rooms->rooms[0]->players));
			return (1);
		}
		i++;
	}
	log_date();
	ft_printf("WARNING: EXCEDED MAX_PLAYER (%d)\n", MAX_PLAYER);
	return (0);
}

static void	reinitialize_player(t_player *player, t_world *world)
{
	if (!world)
		return ;
	player->fd = -1;
	player->status = 0;
	log_date();
	ft_printf("WARNING: REMOVED '%s' FROM list of player\n", player->ip);
	strcpy(player->name, "UNAUTHENTICATED");
	player->quests.len = 0;
	player->hp = player->max_hp;
	player->attack = generate_weighted_attack();
	strcpy(player->status_hp, "healthy");
	world->players->len--;
}

void	remove_player(int client_fd, t_world *world)
{
	t_room		*room;
	t_player	*player;
	char		temp[12];

	if (!world)
		return ;
	log_date();
	ft_printf("INFO: DISCONNECTION Player %d\n", player_id(client_fd, *world));
	player = get_player_by_fd(client_fd, world);
	room = get_room_by_player_fd(client_fd, world);
	snprintf(temp, sizeof(temp), "%d", player->fd);
	remove_from(temp, &(room->players));
	log_date();
	ft_printf("INFO: REMOVED '%s' FROM room (%s)\n", player->ip, room->name);
	merge(&(player->items), &(room->items));
	reinitialize_player(player, world);
	mess(world);
}
