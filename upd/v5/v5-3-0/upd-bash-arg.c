void
upd_bash_arg(int argc, char *argv[], struct opt_s *flags) P_NOEXCEPT
{
        int i, j;

        for (i = 1; i < argc; i++) {
                if (argv[i][0] == '-') {
                        for (j = 1; argv[i][j] != '\0'; j++) 
                                upd_collect_flags(argv[i][j], flags);
                }
        }
}

