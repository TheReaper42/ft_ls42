#include "ft_ls.h"

t_opts parse_opts(int argc, char **argv, int *first_path)
{
    t_opts opts;
    ft_bzero(&opts, sizeof(t_opts));

    *first_path = argc;

    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-' && argv[i][1] != '\0') // флаг
        {
            for (int j = 1; argv[i][j]; j++)
            {
                if (argv[i][j] == 'l') opts.l = 1;
                else if (argv[i][j] == 'R') opts.R = 1;
                else if (argv[i][j] == 'a') opts.a = 1;
                else if (argv[i][j] == 'r') opts.r = 1;
                else if (argv[i][j] == 't') opts.t = 1;
                else if (argv[i][j] == 'u') opts.u = 1;
                else if (argv[i][j] == 'd') opts.d = 1;
                else if (argv[i][j] == 'f') 
                {
                    opts.f = 1;
                    opts.a = 1;
                }
                else if (argv[i][j] == 'g') opts.g = 1;
                else
                {
                    ft_printf("ft_ls: invalid option -- '%c'\n", argv[i][j]);
                    ft_printf("Usage: ft_ls [-lRartfug] [file...]\n");
                    exit(1);
                }
            }
        }
        else
        {
            if (*first_path == argc)
                *first_path = i;
        }
    }

    return opts;
}
