#ifndef DATAFRAME_H
#define DATAFRAME_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "matrix.h"
#include "series.h"

class Dataframe {
    friend std::ostream& operator<<(std::ostream& out, const Dataframe& df);

    public:
        Dataframe();
        ~Dataframe();
        Dataframe(std::string fname, char del);
        Dataframe(std::string fname, char del, std::vector<std::string> columns);
        Dataframe(const Dataframe& source);
        Dataframe& operator=(const Dataframe& source);

        template <typename T>
        T pop_front(std::vector<T>& v){
            // T value = std::move()
            T front = v.front();
            v.erase(v.begin());
            return front;
        }

        Dataframe head(int num_rows=5);
        void drop_columns(const std::string column);
        void drop_columns(const std::vector<std::string> columns);
        Series extract(const std::string column);
        std::vector<Series> extract(const std::vector<std::string> column);
        Matrix get_shape();
        std::vector<Series> get_data();
        std::vector<std::string> get_columns();


    protected:
        void find_best_indent();
        void read();
        std::vector<std::string> split(const std::string& line, char del);
        bool verify_columns(std::vector<std::string>& columns) const;

    private:
        std::string m_fname;
        char m_del=',';
        size_t m_num_rows {0};
        const size_t MAX_LINES_PRINT {11};
        std::vector<std::string> m_columns;
        std::vector<Series> data;
        size_t best_indent {0};
        const size_t INDENT {2};
};

#endif
