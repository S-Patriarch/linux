#define COLOR "\033[33m"

P_BEGIN_DECLS

struct upd_s {
        char upd_pm[10];
};

struct opt_s {
        int f;
        int u;
        int c;
};

extern void upd_logo (void) P_NOEXCEPT;
extern void upd_help (void) P_NOEXCEPT;

extern void upd_collect_flags (char ch, struct opt_s *flags) P_NOEXCEPT;
extern void upd_bash_arg (int argc, char *argv[], struct opt_s *flags) P_NOEXCEPT;

extern int upd_detect_package_manager (struct upd_s *upd) P_NOEXCEPT;
extern void upd_command_system (struct upd_s *upd, struct opt_s *flags) P_NOEXCEPT;
extern unsigned char upd_network_check (void) P_NOEXCEPT;

P_END_DECLS

