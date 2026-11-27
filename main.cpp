#include "App.h"
#include <iostream>

int main() {
    App app("data/");

    if (!app.loadAllData())
        std::cout << "Some data files could not be loaded. "
                     "The app will still run with the data that is available.\n";

    app.run();
    return 0;
}
