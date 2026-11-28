
#include "UnixFileSystem.h"

#include <iostream>

using namespace std;
using namespace unix_system;

int main()
{
    UnixFileSystem fileSystem;

    cout << "===== UNIX FILE SYSTEM TEST =====" << endl;

    cout << "\n1. pwd" << endl;
    cout << fileSystem.Pwd() << endl;

    cout << "\n2. ls" << endl;
    cout << fileSystem.Ls() << endl;

    cout << "\n3. mkdir test" << endl;
    cout << fileSystem.Mkdir("test") << endl;

    cout << "\n4. touch report.txt" << endl;
    cout << fileSystem.Touch("report.txt") << endl;

    cout << "\n5. ls" << endl;
    cout << fileSystem.Ls() << endl;

    cout << "\n6. cd test" << endl;
    cout << fileSystem.Cd("test") << endl;

    cout << "\n7. pwd" << endl;
    cout << fileSystem.Pwd() << endl;

    cout << "\n===== TEST FINISHED =====" << endl;

    return 0;
}
