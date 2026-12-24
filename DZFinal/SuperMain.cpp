#include <iostream>
#include <Windows.h>
#include <cmath>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand(time(NULL));

    std::cout << "Задание 1\n";

    double t0 = 0.0, t1 = 1.0, t2 = 2.0, t3 = 3.0;
    double p0 = -10.0, p1 = 5.0, p2 = 12.0, p3 = 11.0;

    double Raznost1Poridka1 = (p1 - p0) / (t1 - t0);
    double Raznost1Poridka2 = (p2 - p1) / (t2 - t1);
    double Raznost1Poridka3 = (p3 - p2) / (t3 - t2);

    double DelenRaznosti2Poridok1 = (Raznost1Poridka2 - Raznost1Poridka1) / (t2 - t0);
    double DelenRaznosti2Poridok2 = (Raznost1Poridka3 - Raznost1Poridka2) / (t3 - t1);

    double DelenRaznosti3Poridok = (DelenRaznosti2Poridok2 - DelenRaznosti2Poridok1) / (t3 - t0);

    double a0 = p0;
    double a1 = Raznost1Poridka1;
    double a2 = DelenRaznosti2Poridok1;
    double a3 = DelenRaznosti3Poridok;

    double MomentTime = 1.5;
    double Money1_5Month = a0 + a1 * (MomentTime - t0)
        + a2 * (MomentTime - t0) * (MomentTime - t1)
        + a3 * (MomentTime - t0) * (MomentTime - t1) * (MomentTime - t2);

    std::cout << "Коэффициенты Ньютона a0 = " << a0 << ", a1 = " << a1
        << ", a2 = " << a2 << ", a3 = " << a3 << "\n";
    std::cout << "Прибыль при t = 1.5 месяцев " << Money1_5Month << " тысяч рублей\n";

    double CheckPogresh = 1e-6;
    if (std::fabs(a0 - (-10.0)) < CheckPogresh && std::fabs(a1 - 15.0) < CheckPogresh &&
        std::fabs(a2 - (-4.0)) < CheckPogresh && std::fabs(a3 - 0.0) < CheckPogresh &&
        std::fabs(Money1_5Month - 9.5) < CheckPogresh)
    {
        std::cout << "Сравнение с ручным расчётом полное совпадение.\n";
    }

    std::cout << "\nЗадание 2\n";

    double LeftGranichOtrezka = 0.0;
    double RightGranichOtrezok = 1.0;
    double TochCoreni = 1e-6;
    double MidGranichOtrezka = 0.0;
    double ErrorBisection = 0.0;
    int ShetchkIteraci = 0;

    while ((RightGranichOtrezok - LeftGranichOtrezka) / 2.0 > TochCoreni)
    {
        MidGranichOtrezka = (LeftGranichOtrezka + RightGranichOtrezok) / 2.0;

        double ZnachenieLeftOtrezka = a0 + a1 * (LeftGranichOtrezka - t0)
            + a2 * (LeftGranichOtrezka - t0) * (LeftGranichOtrezka - t1)
            + a3 * (LeftGranichOtrezka - t0) * (LeftGranichOtrezka - t1) * (LeftGranichOtrezka - t2);

        double ZnachenieMidOtrezka = a0 + a1 * (MidGranichOtrezka - t0)
            + a2 * (MidGranichOtrezka - t0) * (MidGranichOtrezka - t1)
            + a3 * (MidGranichOtrezka - t0) * (MidGranichOtrezka - t1) * (MidGranichOtrezka - t2);

        if (std::fabs(ZnachenieMidOtrezka) < 1e-12)
        {
            break;
        }
        else if (ZnachenieLeftOtrezka * ZnachenieMidOtrezka < 0.0)
        {
            RightGranichOtrezok = MidGranichOtrezka;
        }
        else
        {
            LeftGranichOtrezka = MidGranichOtrezka;
        }
        ShetchkIteraci++;
    }

    double Root = (LeftGranichOtrezka + RightGranichOtrezok) / 2.0;
    ErrorBisection = (RightGranichOtrezok - LeftGranichOtrezka) / 2.0;

    std::cout << "Найденный корень (срок безубыточности) " << Root << " месяцев\n";
    std::cout << "Погрешность программного расчёта " << ErrorBisection << " месяцев (итераций " << ShetchkIteraci << ")\n";
    std::cout << "Ручной расчёт (3 итерации) 0.5625 +- 0.0625 месяцев\n";
    std::cout << "Разница между точным и ручным корнем " << std::fabs(Root - 0.5625) << " месяцев\n";

    std::cout << "\nЗадание 3\n";

    double DownPredelIntegral = 0.0;
    double UpPredelIntegral = 3.0;
    double TochnostIntegrala = 1e-4;

    int n = 3;
    double h = (UpPredelIntegral - DownPredelIntegral) / n;

    double ZnacheniePervoiIntegral = a0 + a1 * (DownPredelIntegral - t0) + a2 * (DownPredelIntegral - t0) * (DownPredelIntegral - t1) + a3 * (DownPredelIntegral - t0) * (DownPredelIntegral - t1) * (DownPredelIntegral - t2);
    double ZnacheniePosledIntegral = a0 + a1 * (UpPredelIntegral - t0) + a2 * (UpPredelIntegral - t0) * (UpPredelIntegral - t1) + a3 * (UpPredelIntegral - t0) * (UpPredelIntegral - t1) * (UpPredelIntegral - t2);
    double SummaFictionAllUzlah = (ZnacheniePervoiIntegral + ZnacheniePosledIntegral) / 2.0;

    for (int i = 1; i < n; i++)
    {
        double x = DownPredelIntegral + i * h;
        double FictionalNuitonMnogoChlen = a0 + a1 * (x - t0) + a2 * (x - t0) * (x - t1) + a3 * (x - t0) * (x - t1) * (x - t2);
        SummaFictionAllUzlah += FictionalNuitonMnogoChlen;
    }
    double ProshlIntegral = SummaFictionAllUzlah * h;
    double SaveIntegralN3 = ProshlIntegral;

    double TekushIntegral = 0.0;
    double SaveIntegralN6 = 0.0;
    double TochnostIntegralaRunge = 0.0;
    double SavePogreshnistRungeN6 = 0.0;

    while (true)
    {
        n = n * 2;
        h = (UpPredelIntegral - DownPredelIntegral) / n;

        double TekushSummaUzlX2 = (ZnacheniePervoiIntegral + ZnacheniePosledIntegral) / 2.0;
        for (int i = 1; i < n; i++)
        {
            double x = DownPredelIntegral + i * h;
            double FictionalNuitonMnogoChlen = a0 + a1 * (x - t0) + a2 * (x - t0) * (x - t1) + a3 * (x - t0) * (x - t1) * (x - t2);
            TekushSummaUzlX2 += FictionalNuitonMnogoChlen;
        }
        TekushIntegral = TekushSummaUzlX2 * h;

        TochnostIntegralaRunge = std::fabs(TekushIntegral - ProshlIntegral) / 3.0;

        if (n == 6)
        {
            SaveIntegralN6 = TekushIntegral;
            SavePogreshnistRungeN6 = TochnostIntegralaRunge;
        }

        if (TochnostIntegralaRunge <= TochnostIntegrala)
        {
            break;
        }

        ProshlIntegral = TekushIntegral;
    }

    double UtochnenIntegral = TekushIntegral + (TekushIntegral - ProshlIntegral) / 3.0;

    std::cout << "Промежуточные значения (как в ручном расчёте)\n";
    std::cout << "При n = 3 " << SaveIntegralN3 << " тысяч рублей\n";
    std::cout << "При n = 6 " << SaveIntegralN6 << " тысяч рублей (погрешность Рунге " << SavePogreshnistRungeN6 << " тысяч рублей)\n";
    std::cout << "Итоговый программный расчёт (при точности " << TochnostIntegrala << ")\n";
    std::cout << "Число разбиений n = " << n << "\n";
    std::cout << "Интеграл методом трапеций " << TekushIntegral << " тысяч рублей\n";
    std::cout << "Оценка погрешности по Рунге " << TochnostIntegralaRunge << " тысяч рублей\n";
    std::cout << "Уточнённое значение интеграла " << UtochnenIntegral << " тысяч рублей\n";

    return 0;
}
