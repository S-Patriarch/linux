// Copyright (C) 2026, S-Patriarch

/* 
 * upd - утилита командной строки.
 * Она предоставляет команды для обновления и очистке системы после обновления.
 * upd работает с такими менеджерами пакетов, как apt, dnf, pacman, zypper.  
 */

#include <ph.h>
#include <plc/plc.h>
#include "ver.h"
#include "main.h"

#include "upd-logo.c"
#include "upd-help.c"
#include "upd-arguments-flags.c"
#include "upd-detect-package-manager.c"
#include "upd-command-system.c"
#include "upd-network-check.c"

int 
main(int argc, char *argv[])
{
        struct err_s error = {0, 0, 0};
        struct opt_s flags = {0, 0, 0};
        struct pm_s pm = {0, 0, 0, 0};

        if (argc == 2) {
                unsigned char is_check;

                p_clrscr();
                upd_logo();
                putchar((int)'\n');

                printf("[ .... ] Checking the package manager ");
                fflush(stdout);
                is_check = upd_detect_package_manager(&pm);
                if (is_check == P_TRUE) {
                        printf("\r["P_CFG"  OK  "P_CR"]\n");
                        error.pm = 0;
                } else if (is_check == P_FALSE) {
                        printf("\r["P_CFR"FAILED"P_CR"]\n");
                        error.pm = 1;
                }
                fflush(stdout);

                printf("[ .... ] Checking the entered parameter ");
                fflush(stdout);
                is_check = upd_bash_arg(argc, argv, &flags);
                if (is_check == P_TRUE) { 
                        printf("\r["P_CFG"  OK  "P_CR"]\n");
                        error.arg = 0;
                } else if (is_check == P_FALSE) {
                        printf("\r["P_CFR"FAILED"P_CR"]\n");
                        error.arg = 1;
                }
                fflush(stdout);

                printf("[ .... ] Checking the internet connection ");
                fflush(stdout);
                is_check = upd_network_check();
                if (is_check == P_TRUE) {
                        printf("\r["P_CFG"  OK  "P_CR"]\n");
                        error.net = 0;
                } else if (is_check == P_FALSE) {
                        printf("\r["P_CFR"FAILED"P_CR"]\n");
                        error.net = 1;
                }
                fflush(stdout);

                putchar((int)'\n');

                if (error.pm == 1 || error.arg == 1 || error.net == 1) {
                        goto werror;
                } else {
                        p_timer_start();
                        upd_command_system(&pm, &flags);
                        p_timer_stop();
                        putchar((int)'\n');
                        printf("Time spent: %.2f minutes\n", 
                               p_duration_minutes());
                }
        } else {
                p_clrscr();
                upd_logo();
                putchar((int)'\n');
                upd_help();
                putchar((int)'\n');
                exit(P_EXIT_SUCCESS);
        }

werror:
        if (error.pm == 1) 
                printf(P_CFY"W:"P_CR" The package manager is not known\n");
        if (error.arg == 1) 
                printf(P_CFY"W:"P_CR" Command line option [%s] unclear\n", 
                       argv[1]);   
        if (error.net == 1) {
                printf(P_CFY"W:"P_CR" No internet connection\n");
                if (flags.c == 1) {
                        putchar((int)'\n');
                        p_timer_start();
                        upd_command_system(&pm, &flags);
                        p_timer_stop();
                        putchar((int)'\n');
                        printf("Time spent: %.2f minutes\n", 
                               p_duration_minutes());
                }
        }

        putchar((int)'\n');
        exit(P_EXIT_SUCCESS);
}

