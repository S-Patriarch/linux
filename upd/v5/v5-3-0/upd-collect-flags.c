void 
upd_collect_flags(char ch, struct opt_s *flags) P_NOEXCEPT
{
        if      (ch == 'f') { flags->f = 1; }
        else if (ch == 'u') { flags->u = 1; }
        else if (ch == 'c') { flags->c = 1; }
}

