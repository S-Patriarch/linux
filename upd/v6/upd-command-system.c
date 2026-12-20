void 
upd_command_system(struct pm_s *pm, struct opt_s *flags) P_NOEXCEPT
{
        if (pm->a == 1) {
                if (flags->f == 1) {
                        system("sudo apt update");
                        system("sudo apt full-upgrade -y");
                        system("sudo apt autoremove -y");
                        system("sudo apt autoclean -y");
                        system("sudo apt clean -y");
                }
                if (flags->c == 1) {
                        system("sudo apt autoremove -y");
                        system("sudo apt autoclean -y");
                        system("sudo apt clean -y");
                }
                if (flags->u == 1) {
                        system("sudo apt update");
                        system("sudo apt full-upgrade -y");
                }
        }

        if (pm->d == 1) {
                if (flags->f == 1) {
                        system("sudo dnf check-update");
                        system("sudo dnf upgrade --refresh -y");
                        system("sudo dnf autoremove -y");
                        system("sudo dnf clean all -y");
                }
                if (flags->c == 1) {
                        system("sudo dnf autoremove -y");
                        system("sudo dnf clean all -y");
                }
                if (flags->u == 1) {
                        system("sudo dnf check-update");
                        system("sudo dnf upgrade --refresh -y");
                }
        }
        
        if (pm->p == 1) {
                if (flags->f == 1) {
                        system("sudo pacman -Syu --noconfirm");
                        system("sudo pacman -Rns --noconfirm");
                        system("sudo pacman -Sc --noconfirm");
                }
                if (flags->c == 1) {
                        system("sudo pacman -Rns --noconfirm");
                        system("sudo pacman -Sc --noconfirm");
                }
                if (flags->u == 1) {
                        system("sudo pacman -Syu --noconfirm");
                }
        }
        
        if (pm->z == 1) {
                if (flags->f == 1) {
                        system("sudo zypper refresh");
                        system("sudo zypper update -y");
                        system("sudo zypper clean --all");
                }
                if (flags->c == 1) {
                        system("sudo zypper clean --all");
                }
                if (flags->u == 1) {
                        system("sudo zypper refresh");
                        system("sudo zypper update -y");
                }
        }
}

