unsigned char
upd_network_check(void) P_NOEXCEPT 
{
        int i, j;
        unsigned char state = P_FALSE;
        const char *port[] = {"443", "80"};
        const char *host[] = {"yandex.ru",
                              "dzen.ru",
                              "mail.ru",
                              "gosuslugi.ru",
                              "rutube.ru"};

        for (i = 0; i < 2 && !state; i++) 
                for (j = 0; j < 5 && !state; j++) 
                        state = p_dcheck(host[j], port[i]);
                
        return(state);
}

