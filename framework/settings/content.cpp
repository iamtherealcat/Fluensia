#include "content.hpp"
#include "../headers/icons.hpp"

namespace fluensia {
namespace {
using namespace icon;
constexpr ImU32 soft = hex(0xEEEEEE), blue = hex(0x6E9DFF), violet = hex(0xA58BFF), pink = hex(0xFF89B5), orange = hex(0xFF9F5C), yellow = hex(0xF5CA4F);

Row Fov(const Shape* shape, float value) { return Slide(shape, "Зона (FOV)", value, 1, 30, "°"); }
Row Smooth(const Shape* shape, float value) { return Slide(shape, "Плавность", value, 1, 20); }

// the same rows for every kind of weapon, each with its own values
Tab Weapon(std::string title, const Shape* shape, bool own, float fov, float smooth, float recoil, float delay, float pause) {
    return {std::move(title), shape, {
        {"Наведение", {Toggle(&gear, "Своя настройка", own), Fov(&circle, fov), Smooth(&drop, smooth),
                       Several(&person, "Хитбоксы", 3, {"Голова", "Грудь", "Живот", "Руки", "Ноги"}),
                       Select(&target, "Цель", 0, {"К прицелу", "Ближайшая", "Мало здоровья", "Опасная"})}},
        {"Отдача", {Slide(&chart, "Контроль отдачи", recoil, 0, 100, "%"), Slide(&stopwatch, "Задержка триггера", delay, 0, 300, "мс", 5),
                    Slide(&clock, "Пауза после убийства", pause, 0, 500, "мс", 5), Toggle(&zoomIn, "Только в зуме")}, {}, 1},
    }};
}
Tab RageWeapon(std::string title, const Shape* shape, bool own, float chance, float damage, float wall) {
    return {std::move(title), shape, {
        {"Рейджбот", {Toggle(&gear, "Своя настройка", own), Slide(&target, "Шанс попадания", chance, 0, 100, "%"), Slide(&heart, "Минимальный урон", damage, 1, 130),
                      Slide(&layers, "Урон сквозь стены", wall, 1, 130), Several(&person, "Хитбоксы", 7, {"Голова", "Грудь", "Живот", "Руки", "Ноги"})}},
        {"Точность", {Select(&expand, "Мультиточки", 1, {"Мало", "Средне", "Много"}), Slide(&chart, "Масштаб точек", 65, 0, 100, "%"), Toggle(&gauge, "Автостоп", true), Toggle(&zoomIn, "Автоскоуп", true)}, {}, 1},
    }};
}
} // namespace

std::vector<Page> Pages() {
    std::vector<Page> p(pageCount);
    p[pLegit] = {"Легит", &navLegit, &navLegitFill, 0, {
        {"Общее", nullptr, {
            {"Наведение", {
                Toggle(&target, "Аимбот", true).Hint("Доводит прицел до цели").Key("M4").Listed().Gear({Toggle(nullptr, "Сквозь стены"), Toggle(nullptr, "Автовыстрел"), Toggle(nullptr, "Прилипание"), Fov(nullptr, 6), Smooth(nullptr, 8)}),
                Toggle(&chart, "Контроль отдачи", true).Hint("Гасит отдачу очереди").Key().Gear({Slide(nullptr, "По горизонтали", 80, 0, 100, "%"), Slide(nullptr, "По вертикали", 85, 0, 100, "%"), Slide(nullptr, "С какой пули", 2, 1, 10)}),
                Toggle(&bolt, "Триггер").Hint("Стреляет, когда цель в прицеле").Key("M5", 1).Listed().Gear({Toggle(nullptr, "Сквозь дым"), Slide(nullptr, "Шанс", 70, 0, 100, "%"), Slide(nullptr, "Задержка", 60, 0, 300, "мс", 5)})}},
            {"Проверки", {
                Toggle(&eye, "Только видимые", true).Hint("Не ведёт сквозь стены"), Toggle(&cloud, "Не через дым", true).Hint("Дым закрывает цель"),
                Toggle(&sun, "Не когда ослеплён", true).Hint("Ждёт, пока пройдёт вспышка"), Toggle(&arrowUp, "Не в прыжке").Hint("Только когда ты на земле"), Toggle(&zoomIn, "Только в зуме").Hint("Для снайперских винтовок"),
                Slide(&stopwatch, "Пауза после убийства", 150, 0, 500, "мс", 5).Needs("Аимбот"), Slide(&clock, "Пауза при смене цели", 80, 0, 500, "мс", 5).Needs("Аимбот")}},
            {"Помощь", {
                Toggle(&clock, "Бэктрек", true).Hint("Попадает туда, где цель была").Key().Gear({Slide(nullptr, "Глубина", 120, 0, 200, "мс", 5), Toggle(nullptr, "Показать след")}), Toggle(&refresh, "Автопистолет").Hint("Держи кнопку, и он стреляет"),
                Toggle(&arrowRight, "Быстрый перевод").Hint("Сразу к следующей цели").Key().Gear({Slide(nullptr, "Скорость", 40, 0, 100, "%")}), Toggle(&zoomIn, "Автовыстрел снайпера").Hint("Стреляет, когда прицел сошёлся")}, {}, 1},
            {"Отрисовка", {
                Toggle(&circle, "Зона аима", true).Hint("Круг FOV вокруг прицела").Tint(soft).Key().Gear({Slide(nullptr, "Толщина", 1, 1, 4), Toggle(nullptr, "Заливка")}), Toggle(&bulb, "Подсветка цели").Hint("Кого сейчас ведёт аим").Tint(violet),
                Toggle(&plus, "Точка прицела").Hint("Для снайперских без прицела"), Toggle(&chart, "Отдача на экране").Hint("Куда уходит очередь")}, {}, 1}}},
        Weapon("Пистолеты", &tabPistol, true, 6, 8, 85, 60, 150), Weapon("Винтовки", &tabRifle, true, 6, 8, 85, 60, 150), Weapon("Снайперки", &tabSniper, false, 3, 12, 0, 40, 250),
        Weapon("ПП", &tabSmg, false, 7, 6, 80, 50, 120), Weapon("Дробовики", &tabShotgun, false, 10, 5, 30, 30, 200)}};
    p[pRage] = {"Рейдж", &navRage, &navRageFill, 0, {
        {"Общее", nullptr, {
            {"Рейджбот", {
                Toggle(&bolt, "Рейджбот").Hint("Сам наводится и стреляет").Key().Gear({Fov(nullptr, 30), Slide(nullptr, "Шанс попадания", 65, 0, 100, "%"), Slide(nullptr, "Минимальный урон", 40, 1, 130)}), Toggle(&target, "Автострельба", true).Hint("Стреляет без нажатия"),
                Toggle(&layers, "Сквозь стены", true).Hint("Считает урон через препятствия"), Toggle(&gauge, "Автостоп", true).Hint("Тормозит перед выстрелом").Key().Gear({Toggle(nullptr, "Между выстрелами", true), Toggle(nullptr, "Только в упор")}), Toggle(&zoomIn, "Автоскоуп", true).Hint("Открывает прицел снайперской")}},
            {"Точность", {Toggle(&wand, "Тихий аим", true).Hint("Прицел на экране не двигается"), Toggle(&expand, "Убрать разброс").Hint("Пули летят в центр")}, {}, 1},
            {"Эксплойты", {
                Toggle(&overlap2, "Двойной выстрел").Hint("Два выстрела подряд").Key("V", 1).Gear({Slide(nullptr, "Заряд", 14, 1, 16), Toggle(nullptr, "Телепорт")}), Toggle(&ghost, "Скрыть выстрелы").Hint("Выстрел не виден сразу").Key("C", 1).Gear({Toggle(nullptr, "Только стоя")}),
                Toggle(&pin, "Быстрый пик").Hint("Возвращает за укрытие").Key("Alt").Gear({Toggle(nullptr, "После выстрела", true), Slide(nullptr, "Радиус", 20, 5, 60)})}, {}, 1}}},
        RageWeapon("Пистолеты", &tabPistol, true, 55, 30, 15), RageWeapon("Винтовки", &tabRifle, false, 60, 35, 20), RageWeapon("Снайперки", &tabSniper, true, 75, 101, 60),
        RageWeapon("ПП", &tabSmg, false, 50, 25, 12), RageWeapon("Дробовики", &tabShotgun, false, 40, 60, 30)}};
    p[pAntiaim] = {"Анти-аим", &navAntiaim, &navAntiaimFill, 0, {{"", nullptr, {
        {"Корпус", {
            Toggle(&shield, "Анти-аим").Hint("Прячет голову за телом").Key().Gear({Select(nullptr, "Наклон", 1, {"Нет", "Вниз", "Вверх"}), Slide(nullptr, "Поворот", 180, 0, 180, "°")}), Toggle(&cube, "Freestanding").Hint("Голова к ближайшей стене").Key("T", 1).Gear({Toggle(nullptr, "Только стоя")}),
            Toggle(&navigation, "Ручной поворот", true).Hint("Влево, вправо и назад").Key().Gear({Toggle(nullptr, "Стрелки на экране", true)})}},
        {"Условия", {
            Toggle(&pencil, "Выкл. с ножом", true).Hint("С ножом корпус прямо"), Toggle(&alert, "Выкл. с гранатой", true).Hint("Не мешает броску"), Toggle(&arrowUp, "Выкл. на лестнице", true).Hint("Не мешает подъёму"),
            Toggle(&mug, "Выкл. в разминке").Hint("До начала матча"), Toggle(&stopwatch, "Выкл. при заморозке", true).Hint("В начале раунда")}},
        {"Движение", {
            Toggle(&stopwatch, "Фейк-лаги").Hint("Другие видят рывки").Key().Gear({Slide(nullptr, "Сила", 6, 1, 14), Toggle(nullptr, "Только в движении", true)}), Toggle(&download, "Фейк-дак").Hint("Стреляет из приседа").Key("Shift").Listed().Gear({Slide(nullptr, "Скорость", 60, 0, 100, "%")}),
            Toggle(&paw, "Медленный шаг").Hint("Тихо и точно").Key("Alt").Gear({Slide(nullptr, "Скорость", 35, 0, 100, "%")}), Select(&arrowRight, "Скольжение ног", 0, {"Как в игре", "Всегда", "Никогда", "Назад"})}, {}, 1},
        {"Десинк", {
            Toggle(&overlap2, "Десинк", true).Hint("Голова не там, где видно").Key().Gear({Slide(nullptr, "Угол", 58, 0, 58, "°"), Toggle(nullptr, "Только стоя")}), Toggle(&refresh, "Инвертер").Hint("Меняет сторону").Key("X", 1),
            Slide(&wave, "Джиттер", 30, 0, 90, "°"), Toggle(&pyramid, "Случайный угол").Hint("Каждый раз по-другому")}, {}, 1}}}}};
    p[pPlayers] = {"Игроки", &navPlayers, &navPlayersFill, 1, {}};
    p[pWorld] = {"Мир", &navWorld, &navWorldFill, 1, {}};
    p[pView] = {"Вид", &navView, &navViewFill, 1, {{"", nullptr, {
        {"Интерфейс", {
            Toggle(&target, "Свой прицел", true).Hint("Рисует прицел поверх игры").Tint(soft).Key().Gear({Slide(nullptr, "Размер", 4, 1, 20), Slide(nullptr, "Зазор", 3, 0, 20), Toggle(nullptr, "Точка в центре")}),
            Toggle(&xCircle, "Хитмаркер", true).Hint("Крестик при попадании").Tint(pink).Key().Gear({Slide(nullptr, "Время", 300, 100, 1000, "мс", 50), Toggle(nullptr, "Урон рядом", true)}),
            Toggle(&navigation, "Трассеры пуль").Hint("Линия полёта пули").Key().Gear({Slide(nullptr, "Время", 2, 1, 10), Toggle(nullptr, "Только мои", true)})}},
        {"Камера", {Slide(&eye, "FOV", 90, 60, 130, "°"), Slide(&zoomIn, "FOV в прицеле", 0, 0, 100, "%"), Link(&monitor, "Соотношение сторон", 0, {"Как в игре", "4:3", "5:4", "16:10", "16:9", "21:9"})}},
        {"Вьюмодель", {Slide(&zoomOut, "FOV модели", 68, 54, 90, "°"), Slide(&arrowRight, "Сдвиг X", 1, -5, 5, "", .1f, 1), Slide(&arrowUp, "Сдвиг Y", 0, -5, 5, "", .1f, 1), Slide(&expand, "Сдвиг Z", -1.5f, -5, 5, "", .1f, 1)}, {}, 1}}}}};
    p[pScreen] = {"Экран", &navScreen, &navScreenFill, 1, {{"", nullptr, {
        {"Окна", {
            Toggle(&flag, "Водяной знак", true).Hint("Строка вверху справа").Dots({Toggle(nullptr, "Кадры и задержка", true), Toggle(nullptr, "Процессор и память", true), Toggle(nullptr, "Аватар", true)}), Toggle(&keyboard, "Клавиши", true).Hint("Какие функции сейчас включены").Dots({Toggle(nullptr, "Только активные"), Toggle(nullptr, "Режим рядом", true)}),
            Toggle(&eye, "Наблюдатели").Hint("Кто смотрит за тобой").Dots({Toggle(nullptr, "Аватары", true)}), Toggle(&doc, "Лог событий").Hint("Попадания и покупки").Dots({Slide(nullptr, "Строк", 6, 2, 12)})}},
        {"Обзор", {
            Toggle(&bell, "Уведомления").Hint("Сообщения в углу экрана").Gear({Slide(nullptr, "Время", 3, 1, 10), Toggle(nullptr, "Звук")}), Toggle(&alert, "Предупреждения").Hint("Огонь, осколки, вспышка").Gear({Toggle(nullptr, "Гранаты", true), Toggle(nullptr, "Огонь", true)}),
            Toggle(&stopwatch, "Бомба").Hint("Сколько осталось до взрыва").Gear({Toggle(nullptr, "Урон рядом", true)}), Toggle(&map, "Радар").Hint("Все игроки на карте").Gear({Slide(nullptr, "Размер", 100, 50, 200, "%", 5), Toggle(nullptr, "Поворачивать", true)}),
            Toggle(&pyramid, "Стрелки", true).Hint("Враги за краем экрана").Gear({Slide(nullptr, "Радиус", 90, 40, 200), Toggle(nullptr, "Расстояние", true)})}, {}, 1}}}}};
    p[pSkins] = {"Скины", &navSkins, &navSkinsFill, 2, {}};
    p[pMisc] = {"Прочее", &navMisc, &navMiscFill, 3, {{"", nullptr, {
        {"Движение", {
            Toggle(&paw, "Банни-хоп", true).Hint("Держи пробел и прыгай").Key("Space").Gear({Slide(nullptr, "Шанс", 100, 0, 100, "%"), Slide(nullptr, "Прыжков подряд", 12, 1, 30)}), Toggle(&plane, "Авто-стрейф", true).Hint("Сам поворачивает в прыжке").Key().Gear({Slide(nullptr, "Плавность", 70, 0, 100, "%"), Toggle(nullptr, "По клавишам", true)}),
            Toggle(&arrowUp, "Джамп-баг").Hint("Прыжок без урона от падения").Key("Q").Gear({Toggle(nullptr, "Со звуком")}), Toggle(&gauge, "Быстрая остановка", true).Hint("Сразу гасит скорость"), Toggle(&lifebuoy, "Помощь стрейфу").Hint("Подправляет мышь в прыжке"),
            Toggle(&pyramid, "Прыжок с края").Hint("Прыгает в последний момент").Key("E").Gear({Toggle(nullptr, "С приседанием", true)}), Toggle(&ghost, "Медленный шаг").Hint("Тихо и медленнее обычного шага").Key("Shift").Gear({Slide(nullptr, "Скорость", 35, 0, 100, "%")}), Toggle(&yenCircle, "Быстрая лестница").Hint("Без замедления на лестнице")}},
        {"Функции", {
            Toggle(&refresh, "Быстрая смена после гранаты", true).Hint("Сразу к оружию"), Toggle(&navigation, "Супер-бросок").Hint("Граната летит дальше"), Link(&pencil, "Нож-бот", 0, {"Выкл", "Обычный", "Со спины", "Всегда"}), Toggle(&stopwatch, "Анти-АФК").Hint("Не даёт выгнать за простой"),
            Toggle(&map, "Радар", true).Hint("Показывает врагов на карте").Key().Gear({Slide(nullptr, "Масштаб", 100, 50, 200, "%", 5)}), Toggle(&alert, "Авто-граната").Hint("Бросок по сохранённой точке").Key().Gear({Toggle(nullptr, "Показать точки", true), Slide(nullptr, "Расстояние", 40, 10, 100, "м")}),
            Toggle(&rosette, "Показать звания", true).Hint("Звания всех в таблице"), Toggle(&briefcase, "Быстрая покупка").Hint("Закуп одной кнопкой")}},
        {"Звук попадания", {
            Link(&person, "В голову", 1, {"Нет", "Колокольчик", "Щелчок", "Металл", "Капля"}), Link(&target, "В тело", 2, {"Нет", "Колокольчик", "Щелчок", "Металл", "Капля"}), Link(&xCircle, "Убийство", 3, {"Нет", "Колокольчик", "Щелчок", "Металл", "Капля"}),
            Link(&heart, "Получен урон", 0, {"Нет", "Колокольчик", "Щелчок", "Металл", "Капля"}), Link(&circle, "Промах", 0, {"Нет", "Колокольчик", "Щелчок", "Металл", "Капля"}), Slide(&wave, "Громкость меню", 60, 0, 100, "%", 5)}, {&note, &refresh, &folder}, 1},
        {"Автозакуп", {Toggle(&card, "Автозакуп").Hint("Покупает в начале раунда").Key().Gear({Select(nullptr, "Основное", 1, {"Нет", "AK-47 / M4", "AWP", "SSG 08"}), Toggle(nullptr, "Броня", true), Toggle(nullptr, "Гранаты", true), Toggle(nullptr, "Набор сапёра", true)})}, {}, 1},
        {"Чат и консоль", {
            Toggle(&checkCircle, "Автопринятие матча", true).Hint("Нажимает «Принять» за тебя"), Toggle(&hash, "Без фильтра мата").Hint("Показывает слова целиком"), Toggle(&chatDots, "Чат врагов").Hint("Видно, что пишут соперники"), Toggle(&console, "Фильтр консоли", true).Hint("Прячет лишние строки"),
            Select(&chatLines, "Фильтр чата", 1, {"Всё", "Радио", "Только свои", "Ничего"}), Several(&doc, "Лог событий", 7, {"Попадания", "Покупки", "Урон", "Бомба", "Голосования"})}, {}, 1}}}}};
    p[pRules] = {"Условия", &navConditions, &navConditions, 3, {{"", nullptr, {
        {"Когда включать", {
            Toggle(&target, "Только с оружием", true).Hint("Без ножа и гранат"), Toggle(&shield, "Только живой", true).Hint("После смерти всё выключено"), Toggle(&users3, "Против ботов").Hint("Для тренировки"), Toggle(&mug, "В разминке", true).Hint("До начала матча"),
            Toggle(&stopwatch, "При заморозке").Hint("В начале раунда")}},
        {"Пауза", {
            Toggle(&eye, "Когда за мной смотрят").Hint("Пока есть наблюдатели").Key().Gear({Toggle(nullptr, "Только соперники", true), Slide(nullptr, "Задержка", 500, 0, 2000, "мс", 50)}), Toggle(&chatDots, "Когда открыт чат", true).Hint("Клавиши не мешают печатать"), Toggle(&monitor, "Когда окно не активно", true).Hint("Игра свёрнута")}},
        {"Правила", {
            Select(&branch, "Последний живой", 1, {"Без изменений", "Тихий", "Rage"}), Select(&heart, "Меньше 30 здоровья", 0, {"Без изменений", "Тихий", "Rage"}), Select(&flag, "Матч-поинт", 0, {"Без изменений", "Тихий", "Rage"}), Select(&briefcase, "Эко-раунд", 0, {"Без изменений", "Тихий", "Rage"})}, {&plus}, 1},
        {"Проверка", {Slide(&gauge, "Как часто", 100, 10, 500, "мс", 10), Slide(&clock, "Плавное включение", 150, 0, 1000, "мс", 10), Toggle(&bell, "Сообщать о смене", true).Hint("Строка в углу экрана")}, {}, 1}}}}};
    p[pConfigs] = {"Конфиги", &navConfigs, &navConfigsFill, 3, {}};
    Row style = Segment(&wand, "Стиль", 0, {}).Hint("Тёмный или светлый вид и цвет акцента").Tint(violet);
    style.icons = {&moon, &sunSmall};
    p[pMenu] = {"Меню", &navMenu, &navMenuFill, 3, {{"", nullptr, {
        {"Общее", {
            Link(&globe, "Язык", 0, {"Русский", "English"}), Link(&expand, "Масштаб меню", 3, {"75%", "90%", "100%", "125%", "150%"}), Link(&userSquare, "Масштаб ESP", 2, {"75%", "90%", "100%", "125%", "150%"}).Hint("Рамки, имена и полосы над игроками"),
            Link(&monitor, "Масштаб окон", 3, {"75%", "90%", "100%", "110%", "125%", "150%"}), Link(&ruler, "Единицы", 0, {"Авто", "Метры", "Футы", "Юниты"})}},
        {"Вид", {
            style, Segment(&layers, "Материал", 0, {"Стекло", "Плотные"}).Wide(160), Slide(&drop, "Затемнение", 10, 50, 100, "%", 5).Hint("Работает со «Стеклом»"), Slide(&leaf, "Размытие", 2, 1, 4).Hint("Работает со «Стеклом»"),
            Segment(&overlap, "Переключатели", 1, {"Тумблер", "Чекбокс", "Точка"}).Wide(196), Press(&rotateSquare, "Сбросить вид", "Сбросить")}},
        {"Небо", {Slide(&columns, "Пиксель облаков", 4, 4, 10), Toggle(&cloud, "Облака плывут", true)}, {}, 1, -1, 95.2f},
        {"Сервис", {
            Link(&shield, "Безопасный режим", 0, {"Вкл", "Выкл"}), Toggle(&refresh, "Синхронизация", true).Hint("Настройки меню в облаке аккаунта"), Toggle(&cast, "Поверх экрана"), Leads(&info, "О программе", "v 0.7.3"), Leads(&chatLines, "Чат", "3 в сети")}, {}, 1}}}}};
    for (auto& page : p) for (auto& tab : page.tabs) for (auto& group : tab.groups) for (auto& row : group.rows) row.Keep();
    for (auto& group : p[pMenu].tabs[0].groups) for (auto& row : group.rows) row.plain = true;     // they are no part of a configuration
    return p;
}
} // namespace fluensia
