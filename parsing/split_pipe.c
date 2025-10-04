/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_pipe.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: byeolee <byeolee@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 14:58:55 by ****              #+#    #+#             */
/*   Updated: 2025/10/04 17:16:36 by byeolee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	split_pipe(char **line, t_token_list *list)
{
	t_token	*node;

	node = (t_token *)malloc(sizeof(t_token));
	if (!node)
		return ;
	node->val = ft_strdup("|");
	node->type = TOK_PIPE;
	node->next = NULL;
	if (!(list->head))
		list->head = node;
	else
		(list->tail)->next = node;
	list->tail = node;
	(*line)++;
}
