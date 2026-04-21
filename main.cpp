#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include<cstdlib>

#include "LineInfo.h"

using namespace std;

const int    LINESIZE = 16;

//use one command line argument
int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            throw domain_error(LineInfo("Usage: diagonal < textstring>", __FILE__, __LINE__));
        }

        //create a file with 16 empty rows, required by with od -c command

        ofstream ofilestreamobj("diagonal.bin",ios::binary | ios::out);
        if (!ofilestreamobj.is_open())
            throw domain_error(LineInfo("Open Failed File: diagonal.bin", __FILE__, __LINE__));

        char const space = '.';

        for (int line = 0; line < LINESIZE; line++)
          for (int column = 0; column < LINESIZE; column++) {
            ofilestreamobj.write(reinterpret_cast<const char*>(&space), sizeof(space));
            if (ofilestreamobj.fail())
              throw domain_error(LineInfo("write() failed", __FILE__, __LINE__));
          }

        //Each line of od outputs is 16 characters 
        //So, to make the output diagonal, we will use 0, 17, 34, ....

        int offset = 0;

for (int w = 1; w < argc; w++) {

    int n = strlen(argv[w]);

    for (int i = 0; i < n; i++) {

        long long pos;

        if (w % 2 == 1) {
            // top left to bottom right
            pos = offset + (LINESIZE + 1) * i;
        } else {
            // top right to bottom left
            pos = offset + (LINESIZE - 1) * (i + 1);
        }

        ofilestreamobj.seekp(pos, ios::beg);
        if (ofilestreamobj.fail())
            throw domain_error(LineInfo("seekp() failed", __FILE__, __LINE__));

        ofilestreamobj.write(reinterpret_cast<const char*>(&argv[w][i]), sizeof(argv[w][i]));
        if (ofilestreamobj.fail())
            throw domain_error(LineInfo("write() failed", __FILE__, __LINE__));
    }

    offset += LINESIZE * LINESIZE;
}

        ofilestreamobj.close();

        cout << endl << "diagonal.bin has been created."              << endl << endl
             <<         "Use od -c diagonal.bin to see the contents." << endl << endl;
    }
    catch (exception& e) {
        cout << e.what() << endl;
        cout << endl << "Press the enter key once or twice to leave..." << endl;
        cin.ignore(); cin.get();
        exit(EXIT_FAILURE);
    }//catch

    exit(EXIT_SUCCESS);

}

