#include "AviaTicket.h"
int main() {
    vector<Request> requests;
    int choice;

    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Додати заявку\n";
        cout << "2. Видалити заявку за ID\n";
        cout << "3. Вивести заявки за пунктом призначення\n";
        cout << "4. Кількість заявок за датами і напрямком\n";
        cout << "5. Вивести всі заявки\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string dest, pass, date;
            cout << "Пункт призначення: ";
            getline(cin, dest);
            cout << "Прізвище та ініціали: ";
            getline(cin, pass);
            cout << "Дата вильоту (YYYY-MM-DD): ";
            getline(cin, date);
            requests.emplace_back(dest, pass, date);
            sort(requests.begin(), requests.end(), compareRequests);
            cout << "Заявку додано.\n";
        }
        else if (choice == 2) {
            int id;
            cout << "Введіть ID заявки: ";
            cin >> id;

            auto it = find_if(requests.begin(), requests.end(),
                [id](const Request& r) { return r.id == id; });

            if (it != requests.end()) {
                requests.erase(it);
                cout << "Заявку видалено.\n";
            }
            else {
                cout << "Заявку не знайдено.\n";
            }
        }

        else if (choice == 3) {
            string dest;
            cout << "Пункт призначення: ";
            getline(cin >> ws, dest);

            for (const auto& r : requests)
                if (r.destination == dest)
                    printRequest(r);
        }

        else if (choice == 4) {
            string dest, d1, d2;
            cout << "Пункт призначення: ";
            getline(cin >> ws, dest);
            cout << "Початкова дата (YYYY-MM-DD): ";
            getline(cin, d1);
            cout << "Кінцева дата (YYYY-MM-DD): ";
            getline(cin, d2);

            int count = 0;
            for (const auto& r : requests)
                if (r.destination == dest &&
                    r.date >= d1 && r.date <= d2)
                    count++;

            cout << "Кількість заявок: " << count << endl;
        }

        else if (choice == 5) {
            for (const auto& r : requests)
                printRequest(r);
        }

    } while (choice != 0);

    return 0;
}