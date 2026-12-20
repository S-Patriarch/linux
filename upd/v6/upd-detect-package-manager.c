unsigned char 
upd_detect_package_manager(struct pm_s *pm) P_NOEXCEPT 
{
        unsigned char state = P_FALSE;
        FILE *f = fopen("/etc/os-release", "r");

        if (f == NULL) 
                return(P_FALSE);

        char line[P_BUFSIZ_256];
        while (fgets(line, sizeof(line), f)) {
                char *id_pos = strstr(line, "ID=");
                if (id_pos != NULL) {
                        /* пропускаем ID= и копируем оставшуюся часть строки  */
                        char *id_value = id_pos + 3;

                        /* удаляем возможные кавычки и пробелы в начале  */
                        while (*id_value == ' ' || 
                               *id_value == '"' || 
                               *id_value == '\'')
                                id_value++;

                        /* убаляем пробелы и кавычки в конце  */
                        size_t len = strlen(id_value);
                        while (len > 0 && (id_value[len-1] == ' '  || 
                                           id_value[len-1] == '"'  || 
                                           id_value[len-1] == '\'' || 
                                           id_value[len-1] == '\n'))
                                id_value[--len] = '\0';

                        if (strcmp(id_value, "debian") == 0) {
                                pm->a = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "ubuntu") == 0) {
                                pm->a = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "fedora") == 0) {
                                pm->d = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "rhel") == 0) {
                                pm->d = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "centos") == 0) {
                                pm->d = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "arch") == 0) {
                                pm->p = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                        if (strcmp(id_value, "opensuse") == 0) {
                                pm->z = 1;
                                state = P_TRUE;
                                goto ret;
                        }
                }
        }

ret:
        p_fclose((FILE **)&f);
        return(state);
}

