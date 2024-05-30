#include "utils.h"
#include "color.h"

void showCat()
{
    printf("<!--\n\
           ◢＼   ☆     ／◣\n\
          ∕    ﹨  ╰╮ ∕    ﹨\n\
         ▏    ～～′′～～   ｜\n\
         ﹨／            ＼∕\n\
             ∕  ●    ● ＼\n\
      ＝＝  ○  ∴· ╰╯ ∴  ○  ＝＝\n\
          ╭──╮           ╭──╮\n\
     ╔═ ∪∪∪═  Setekh&thb  ═∪∪∪═╗\n");
}

void showWelcome()
{
    printf(COLOR_GREEN);
    printf("██╗    ██╗███████╗██╗      ██████╗ ██████╗ ███╗   ███╗███████╗\n");
    printf("██║    ██║██╔════╝██║     ██╔════╝██╔═══██╗████╗ ████║██╔════╝\n");
    printf("██║ █╗ ██║█████╗  ██║     ██║     ██║   ██║██╔████╔██║█████╗  \n");
    printf("██║███╗██║██╔══╝  ██║     ██║     ██║   ██║██║╚██╔╝██║██╔══╝  \n");
    printf("╚███╔███╔╝███████╗███████╗╚██████╗╚██████╔╝██║ ╚═╝ ██║███████╗\n");
    printf(" ╚══╝╚══╝ ╚══════╝╚══════╝ ╚═════╝ ╚═════╝ ╚═╝     ╚═╝╚══════╝\n");
    printf("                                                              \n");
    printf(COLOR_RESET);

    printf(COLOR_CYAN_BOLD);
    printf("  ___ _            _         _  _     _   ___  _    _   \n");
    printf(" / __/ |_ __  _ __| |___ ___| \\| |___| |_|   \\(_)__| |__\n");
    printf(" \\__ \\ | '  \\| '_ \\ / -_)___| .` / -_)  _| |) | (_-< / /\n");
    printf(" |___/_|_|_|_| .__/_\\___|   |_|\\_\\___|\\__|___/|_/__/_\\_\\\n");
    printf("             |_|                                         \n");
    printf("                                                              \n");
    printf(COLOR_RESET);

    printf(COLOR_MAGENTA_BOLD);
    printf("\tCrafted with 💦 ➕ 🕧 by Setekh and THB\n");
    printf(COLOR_RESET);
}