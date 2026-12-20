unsigned char 
upd_collect_flags(char ch, struct opt_s *flags) P_NOEXCEPT
{
        unsigned char state = P_FALSE;

        if      (ch == 'f') { flags->f = 1; state = P_TRUE; }
        else if (ch == 'u') { flags->u = 1; state = P_TRUE; }
        else if (ch == 'c') { flags->c = 1; state = P_TRUE; }

        return(state);
}

unsigned char
upd_bash_arg(int argc, char *argv[], struct opt_s *flags) P_NOEXCEPT
{
        int i, j;
        unsigned char state = P_FALSE;

        for (i = 1; i < argc; i++) {
                if (argv[i][0] == '-') {
                        for (j = 1; argv[i][j] != '\0' && !state; j++) 
                                state = upd_collect_flags(argv[i][j], flags);
                }
        }

        return(state);
}

