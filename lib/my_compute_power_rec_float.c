/*
** EPITECH PROJECT, 2025
** compute power rec
** File description:
** compute power rec float
*/

long double my_compute_power_rec(int nb, int p)
{
    if (p == 0)
        return 1;
    if (p < 0)
        return 1.0f / my_compute_power_rec(nb, -p);
    return nb * my_compute_power_rec(nb, p - 1);
}
