/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   semaphore_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnah <hnah@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:34:30 by hnah              #+#    #+#             */
/*   Updated: 2026/11/30 20:58:11 by hnah             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

/* Store the opened handle in the caller's semaphore pointer. */
static t_status	open_semaphore(sem_t **sem, const char *name,
		unsigned int value)
{
	*sem = sem_open(name, O_CREAT | O_EXCL, 0600, value);
	if (*sem == SEM_FAILED)
		return (ERR_SEM_OPEN);
	return (STATUS_OK);
}

/* From Pipex file_unique: append a decimal candidate suffix in place. */
static char	*append_numeric_suffix(char *suffix, int number)
{
	if (number >= 10)
		suffix = append_numeric_suffix(suffix, number / 10);
	*suffix++ = '0' + number % 10;
	*suffix = '\0';
	return (suffix);
}

/* Keep the open handle and release the temporary name. */
static t_status	unlink_open_semaphore(sem_t **sem, const char *name)
{
	if (sem_unlink(name) == 0)
		return (STATUS_OK);
	if (sem_close(*sem) == -1)
		return (ERR_SEM_CLOSE);
	*sem = NULL;
	return (ERR_SEM_UNLINK);
}

/* Copy the prefix once, leaving room for decimal digits and the terminator. */
t_status	open_unique_semaphore(sem_t **sem, const char *prefix,
		unsigned int value)
{
	char	name[64];
	size_t	prefix_length;
	int		number;

	prefix_length = 0;
	while (prefix[prefix_length]
		&& prefix_length < sizeof(name) - sizeof(int) * 3 - 1)
	{
		name[prefix_length] = prefix[prefix_length];
		prefix_length++;
	}
	if (prefix[prefix_length])
		return (ERR_SEM_OPEN);
	number = 0;
	while (number < INT_MAX)
	{
		append_numeric_suffix(name + prefix_length, number);
		if (open_semaphore(sem, name, value) == STATUS_OK)
			return (unlink_open_semaphore(sem, name));
		if (errno != EEXIST)
			return (ERR_SEM_OPEN);
		number++;
	}
	return (ERR_SEM_OPEN);
}

/* Signals may interrupt a wait without acquiring a semaphore unit. */
t_status	wait_semaphore(sem_t *sem)
{
	while (sem_wait(sem) == -1)
	{
		if (errno != EINTR)
			return (ERR_SEM_WAIT);
	}
	return (STATUS_OK);
}
