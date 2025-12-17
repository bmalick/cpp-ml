#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>

class Matrix {
    friend std::ostream& operator<<(std::ostream& out, const Matrix& m);

    public:
        Matrix();
        ~Matrix();
        Matrix(size_t rows, size_t cols);
        Matrix(size_t rows, size_t cols, std::vector<double> data_param);
        Matrix(const Matrix& source);

        template <typename T>
        Matrix(std::vector<T> data_param) : m_rows(1), m_cols(data_param.size()) {
            for (auto& v : data_param){
                data.push_back(static_cast<double>(v));
            }

        }

        struct Slice {
            size_t start;
            size_t end;
            size_t step=1;
        };

        Matrix slice(const Slice& row_slice, const Slice& col_slice) const;

        void set(size_t i, size_t j, double value);
        static Matrix identity(size_t size);
        static Matrix ones(size_t size);
        double sum();
        Matrix get_row(size_t i) const;
        Matrix get_col(size_t j) const;
        Matrix transpose() const;
        Matrix diagonal() const;
        Matrix reshape(size_t rows, size_t cols) const;
        Matrix minor(size_t i, size_t j) const;
        double det() const;
        Matrix comatrix() const;
        Matrix inverse() const;

        Matrix& operator=(const Matrix& r_mat);
        double operator()(size_t i, size_t j) const;
        double& operator()(size_t i, size_t j);
        void operator+=(const double value);
        void operator-=(const double value);
        void operator*=(const double value);
        void operator/=(const double value);
        Matrix operator+(const Matrix& r_mat) const;
        Matrix operator-(const Matrix& r_mat) const;
        Matrix dot(const Matrix& r_mat) const;
        Matrix operator/(const Matrix& r_mat) const;
        Matrix operator+(const double value) const;
        Matrix operator-(const double value) const;
        Matrix operator*(const double value) const;
        Matrix operator/(const double value) const;
        friend Matrix operator+(double value, const Matrix& mat);
        friend Matrix operator-(double value, const Matrix& mat);
        friend Matrix operator*(double value, const Matrix& mat);
        Matrix pow(const size_t power) const;
        double sum() const;
        double mean() const;

        Matrix mult(const Matrix& r_mat);
        
        Matrix shape() const;
        Matrix concat(const Matrix& m, size_t axis) const;




    private:
        size_t m_rows {};
        size_t m_cols {};
        std::vector<double> data;
        const size_t INDENT {8};

};



#endif
