#pragma once
#include "../settings/content.hpp"
#include "gpu.hpp"

// The page Конфиги: the list of configurations and its bin at the left, the chosen one at the right. Everything works for this run,
// nothing is written to the disk.
namespace fluensia {
class Configs {
public:
    Configs();
    bool Start(Gpu& gpu, Context& ctx);
    void Bind(std::vector<Row*> rows);                      // what a configuration holds; the rows must stay where they are
    void Step(float dt);                                    // every frame, on every page: "Автосохранение"
    void Draw(const Canvas& c, float age);                  // origin: the upper left corner of the window; age: seconds since the page was opened
    void Command(const std::vector<std::string>& words);    // configs filter 1 | pick 2 | load 1 | save 0 | scroll 20 | today 14 10
    std::vector<Group> groups;                              // Автоматически, Облако

private:
    struct Day { int day = 1, month = 0; };
    struct Config {
        int key = 0;                                        // stays the same, its row is drawn with it
        std::string name, from;                             // from: who made it, empty: the user
        Day day;
        int count = 0;                                      // functions that it sets
        std::vector<const char*> parts;                     // on these pages
        bool shared = false;
        int left = 7;                                       // days until it leaves the bin
        bool fresh = false, gone = false;                   // comes in, goes out
        std::vector<Row::Start> values;                     // empty: an example of the list, it changes nothing
    };
    struct Seat { float y = 0, shown = 0; };                // of a row at this moment

    int Count() const;
    uint64_t Print() const;                                 // changes with every value
    std::string Text(Day day) const;
    std::string Remark(const Config& v) const;              // "Rex · 14 ноя · 105 функций"
    bool Fits(const Config& v) const { return !v.gone && (filter == 0 || (filter == 1 ? v.from.empty() : v.shared)); }
    Config* Get(int key);
    std::string Free(const std::string& name) const;        // with a number behind it when there is such a name already
    Config& Add(Config v, size_t at);
    void New();
    void Import();
    void Copy(int key);
    void Save(Config& v);
    void Load(Config& v);
    void Share(Config& v);
    void Name(int key);                                     // its row becomes a text field
    void Delete(int key);
    void Restore(int key);
    void Say(const char* words, const std::string& about, const Shape& icon, const std::string& more = "");

    static Seat Place(const Canvas& c, ImGuiID id, Config& v, bool here, float goal);
    void Head(const Canvas& c);
    void Tools(const Canvas& c);
    void List(const Canvas& c, float top);
    void Line(const Canvas& c, Config& v, float y, float line);
    void Bin(const Canvas& c, float top);
    void Details(const Canvas& c, float top);
    void Card(const Canvas& c, float top, Config* v);
    void Toast(const Canvas& c);
    void OpenRow(const Canvas& c, ImGuiID id, Box b, int key);
    void OpenImport(const Canvas& c, ImGuiID id, Box b);

    std::vector<Config> list, bin;
    int chosen = 1, active = 1, last = 0;                   // keys; last: of the newest configuration
    int shownKey = 1, before = 0;                           // what the details show, what they showed
    float turnWait = 0;                                     // seconds since another one was chosen
    int filter = 0;
    bool keeps = false;                                     // "Автосохранение"
    Day today;
    int naming = 0;                                         // the row whose name is typed
    float nameAge = 0;                                      // seconds since then
    std::string name, code;
    bool reveal = false;                                    // the last row must be seen
    std::string said;
    const Shape* sign = nullptr;
    float saidAge = 0;
    bool saidNew = false;
    float scroll = -1;                                      // of a script
    std::vector<Row*> functions;
    int first = 0;                                          // functions that were on at the beginning
    uint64_t print = 0;
    float still = -1;                                       // seconds since the last change, below 0: everything is saved
};
} // namespace fluensia
