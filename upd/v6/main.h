#define CR  "\033[0m"  /* reset  */
#define CFR "\033[31m" /* red  */
#define CFG "\033[32m" /* green  */
#define CFY "\033[33m" /* yellow */

P_BEGIN_DECLS

/* Структура введенных параметров.
   Каждый параметр принимает значение 0 или 1.  */
struct opt_s {
        unsigned char f; /* обновление и очистка  */
        unsigned char u; /* обновление  */
        unsigned char c; /* очистка  */
};

/* Структура определяемых пакетных менеджеров.
   Каждый параметр принимает значение 0 или 1.  */
struct pm_s {
        unsigned char a; /* apt  */
        unsigned char d; /* dnf  */
        unsigned char p; /* pacman  */
        unsigned char z; /* zypper  */
};

/* Структура состояния ошибок.  
   Каждый параметр принимает значение 0 или 1.  */
struct err_s {
        unsigned char arg; /* ошибка в введенном параметре  */
        unsigned char pm;  /* ошибка в пакетном менеджере  */
        unsigned char net; /* ошибка интернета  */
};

extern void upd_logo (void) P_NOEXCEPT;
extern void upd_help (void) P_NOEXCEPT;

extern unsigned char upd_collect_flags (char ch, struct opt_s *flags) 
        P_NOEXCEPT;
extern unsigned char upd_bash_arg (int argc, char *argv[], struct opt_s *flags) 
        P_NOEXCEPT;

extern unsigned char upd_network_check (void) P_NOEXCEPT;
extern unsigned char upd_detect_package_manager (struct pm_s *pm) P_NOEXCEPT;
extern void upd_command_system (struct pm_s *pm, struct opt_s *flags) 
        P_NOEXCEPT;

P_END_DECLS

