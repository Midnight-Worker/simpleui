#include <ncurses.h>
#include "ui.h"

static const char *menu_items[] = {
    "Neues Spiel",
    "Einstellungen",
    "Info",
    "Beenden"
};

static const int menu_count = sizeof(menu_items) / sizeof(menu_items[0]);

void ui_init(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void ui_shutdown(void)
{
    endwin();
}

static void draw_menu(int selected)
{
    clear();

    mvprintw(1, 2, "Kleines ncurses Projekt");
    mvprintw(2, 2, "Mit Pfeiltasten waehlen, Enter bestaetigen, q beendet");

    for (int i = 0; i < menu_count; i++)
    {
        if (i == selected)
        {
            attron(A_REVERSE);
            mvprintw(5 + i, 4, "%s", menu_items[i]);
            attroff(A_REVERSE);
        }
        else
        {
            mvprintw(5 + i, 4, "%s", menu_items[i]);
        }
    }

    refresh();
}

static void show_message(const char *title, const char *text)
{
    clear();
    mvprintw(2, 2, "%s", title);
    mvprintw(4, 2, "%s", text);
    mvprintw(6, 2, "Taste druecken, um zurueckzugehen...");
    refresh();
    getch();
}

void ui_run(void)
{
    int selected = 0;
    int running = 1;

    while (running)
    {
        draw_menu(selected);

        int ch = getch();

        switch (ch)
        {
            case KEY_UP:
                selected--;
                if (selected < 0)
                {
                    selected = menu_count - 1;
                }
                break;

            case KEY_DOWN:
                selected++;
                if (selected >= menu_count)
                {
                    selected = 0;
                }
                break;

            case '\n':
            case KEY_ENTER:
                switch (selected)
                {
                    case 0:
                        show_message("Neues Spiel", "Hier koennte spaeter Spielcode starten.");
                        break;

                    case 1:
                        show_message("Einstellungen", "Hier koennten Optionen angezeigt werden.");
                        break;

                    case 2:
                        show_message("Info", "Dies ist ein einfaches ncurses Beispielprojekt.");
                        break;

                    case 3:
                        running = 0;
                        break;
                }
                break;

            case 'q':
            case 'Q':
                running = 0;
                break;
        }
    }
}
