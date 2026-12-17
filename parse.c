/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: kseltenr <kseltenr@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/17 15:20:30 by kseltenr         #+#    #+#              */
/*   Updated: 2026/12/17 15:48:43 by kseltenr        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "aicu.h"

void handle_error(e_err error){
	write(2, "ERROR", 6);
	exit(1);
}
void parse(int ac, char **av){
	if (ac > 2)
		handle_error();
	else if (ac == 2)
		parse_file(av[1]);
	else
		parse_input

}
