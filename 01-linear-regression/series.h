#ifndef SERIES_H
#define SERIES_H

#include <string>
#include <vector>

#include "matrix.h"

class Dataframe;

class Series {
    friend class Dataframe;
    friend std::ostream& operator<<(std::ostream& out, const Dataframe& df);
    friend std::ostream& operator<<(std::ostream& out, const Series& values);

    public:
        Series();
        ~Series();
        Series(std::vector<std::string> data);
        Series(const Series& source);
        Series& operator=(const Series& source);
        Matrix get_array();

    protected:
        void convert2double();


    private:
        const size_t MAX_LINES_PRINT {11};
        std::string m_name {"None"};
        std::vector<std::string> m_data;
        Matrix array;

};



#endif
