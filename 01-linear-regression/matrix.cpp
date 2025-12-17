#include <iomanip>
#include <cassert>

#include "matrix.h"

Matrix::Matrix(){}

Matrix::~Matrix(){}

Matrix::Matrix(size_t rows, size_t cols) : m_rows(rows), m_cols(cols) {
    data = std::vector<double>(m_rows*m_cols);
}

Matrix::Matrix(size_t rows, size_t cols, std::vector<double> data_param) : m_rows(rows), m_cols(cols), data(data_param) {
    assert (data_param.size()==rows*cols);
}

Matrix::Matrix(const Matrix& source): m_rows(source.m_rows), m_cols(source.m_cols), data(source.data) {}

void Matrix::set(size_t i, size_t j, double value){
    assert (i<m_rows && j<m_cols);
    data[i * m_cols + j] = value;
}

Matrix Matrix::identity(size_t size){
    Matrix mat(size, size);
    for (size_t i=0; i<mat.m_rows; i++){
        for (size_t j=0; j<mat.m_cols; j++){
            if (i==j) mat.set(i,j,1);
        }
    }
    return mat;
}

Matrix Matrix::ones(size_t size){
    Matrix mat(size, size);
    for (size_t i=0; i<mat.m_rows; i++){
        for (size_t j=0; j<mat.m_cols; j++){
            mat.set(i,j,1);
        }
    }
    return mat;
}

Matrix& Matrix::operator=(const Matrix& r_mat){
    if (this != &r_mat){
        // delete
        m_rows = r_mat.m_rows;
        m_cols = r_mat.m_cols;
        data = r_mat.data;
    }
    return *this;
}

double Matrix::sum(){
    double res{0};
    for (auto v : data)
        res+=v;
    return res;
}

Matrix Matrix::get_row(size_t i) const {
    assert (i<m_rows);
    Matrix mat(1,m_cols);
    for (size_t j=0; j<mat.m_cols; j++){
        mat.set(0,j,operator()(i,j));
    }
    return mat;
}

Matrix Matrix::get_col(size_t j) const {
    assert (j<m_cols);
    Matrix mat(m_rows,1);
    for (size_t i=0; i<mat.m_rows; i++){
        mat.set(i,0,operator()(i,j));
    }
    return mat;
}

Matrix Matrix::transpose() const {
    Matrix out(m_cols,m_rows);
    for (size_t i=0; i<out.m_rows; i++){
        for (size_t j=0; j<out.m_cols; j++){
            out.set(i,j, operator()(j,i));
        }
    }
    return out;
}


Matrix Matrix::diagonal() const {
    Matrix mat(m_cols,m_rows);
    for (size_t i=0; i<mat.m_rows; i++){
        for (size_t j=0; j<mat.m_cols; j++){
            if (i==j)
                mat.set(i,j, operator()(j,i));
        }
    }
    return mat;

}

std::ostream& operator<<(std::ostream& out, const Matrix& m){
    out << "matrix([";
    out << "[";
    for (size_t i=0; i<m.m_rows; i++){
        if (i>0) out << std::right << std::setw(m.INDENT+1) << "["  ;
        for (size_t j=0; j<m.m_cols; j++){
            out << std::setprecision(6) << m(i,j);
            if (j<m.m_cols-1) out << ", ";
        }
        if (i<m.m_rows-1)
            out << "]" << std::endl;
    }
    out << "]])";
    return out;
}

double Matrix::operator()(size_t i, size_t j) const{
    assert (i<m_rows && j<m_cols);
    return data[i * m_cols + j];
}

double& Matrix::operator()(size_t i, size_t j) {
    assert (i<m_rows && j<m_cols);
    return data[i * m_cols + j];
}

void Matrix::operator+=(const double value){
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            operator()(i,j) += value;
        }
    }
}

void Matrix::operator-=(const double value){
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            operator()(i,j) -= value;
        }
    }
}

void Matrix::operator*=(const double value){
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            operator()(i,j) *= value;
        }
    }
}

void Matrix::operator/=(const double value){
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            operator()(i,j) /= value;
        }
    }
}


Matrix Matrix::operator+(const Matrix& r_mat) const {
    assert (m_rows==r_mat.m_rows && m_cols==r_mat.m_cols);
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) + r_mat(i,j);
        }
    }
    return mat;
}

Matrix Matrix::operator-(const Matrix& r_mat) const {
    assert (m_rows==r_mat.m_rows && m_cols==r_mat.m_cols);
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) - r_mat(i,j);
        }
    }
    return mat;
}

Matrix Matrix::dot(const Matrix& r_mat) const {
    assert ((m_rows==r_mat.m_rows && m_cols==r_mat.m_cols) && ".dot(): Matrices must have the same shape");
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) * r_mat(i,j);
        }
    }
    return mat;
}

Matrix Matrix::operator/(const Matrix& r_mat) const {
    assert (m_rows==r_mat.m_rows && m_cols==r_mat.m_cols);
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) / r_mat(i,j);
        }
    }
    return mat;
}

Matrix Matrix::operator+(const double value) const {
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) + value;
        }
    }
    return mat;
}

Matrix Matrix::operator-(const double value) const {
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) - value;
        }
    }
    return mat;
}

Matrix Matrix::operator*(const double value) const {
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) * value;
        }
    }
    return mat;
}

Matrix Matrix::operator/(const double value) const {
    Matrix mat(m_rows, m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            mat(i,j) = operator()(i,j) / value;
        }
    }
    return mat;
}


Matrix operator+(double value, const Matrix& mat) {
    return mat + value;
}

Matrix operator*(double value, const Matrix& mat) {
    return mat * value;
}

Matrix operator-(double value, const Matrix& mat) {
    return mat - value;
}

Matrix Matrix::mult(const Matrix& r_mat) {
    assert ((m_cols==r_mat.m_rows) && "Number of columns of mat1 must be the same number of row of mat2");
    Matrix mat(m_rows, r_mat.m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<r_mat.m_cols; j++){
            mat(i,j) = get_row(i).dot(r_mat.get_col(j).transpose()).sum();
        }
    }
    return mat;
}

Matrix Matrix::shape() const {
    Matrix s(std::vector<size_t> {m_rows, m_cols});
    return s;
}


Matrix Matrix::concat(const Matrix& m, size_t axis) const {
    if (axis==1){
        assert(m_cols==m.m_cols);
        size_t new_rows  = m_rows + m.m_rows;
        Matrix out(new_rows,m_cols);
        std::copy(data.begin(), data.end(),
                out.data.begin());
        std::copy(m.data.begin(), m.data.end(),
                out.data.begin() + data.size());
        return out;
    }
    else if (axis==0){
        Matrix m1 = this->transpose();
        Matrix m2 = m.transpose();
        return m1.concat(m2, 1).transpose();
    }
    assert(false && "Invalid axis");
    return Matrix();

}

Matrix Matrix::reshape(size_t rows, size_t cols) const {
    assert ((rows*cols==m_rows*m_cols) && "Invalid shape");
    Matrix out(rows, cols, data);
    return out;
}

Matrix Matrix::slice(const Slice& row_slice, const Slice& col_slice) const {
    assert(row_slice.end <= m_rows);
    assert(col_slice.end <= m_cols);

    size_t row_num = (row_slice.end - row_slice.start) / row_slice.step + 1;
    size_t col_num = (col_slice.end - col_slice.start) / col_slice.step + 1;
    Matrix out(row_num,col_num);
    for (size_t i{0}; i<row_num; i++){
        for (size_t j{0}; j<col_num; j++){
            out.set(i, j, operator()(row_slice.start + i*row_slice.step,
                        col_slice.start + j*col_slice.step));
        }
    }

    return out;

}


Matrix Matrix::minor(size_t i, size_t j) const {
    assert ((i<m_rows && j<m_cols) && "Invalid row or column");
    std::vector<double> out_data;
    for (size_t row{0}; row<m_rows; row++){
        for (size_t col{0}; col<m_cols; col++){
            if ((i!=row) && (j!=col) ){
                out_data.push_back(this->operator()(row,col));
            }
        }
    }
    Matrix out(m_rows-1,m_cols-1,out_data);
    return out;
}


double Matrix::det() const {
    assert((m_rows==m_cols) && "Must be square matrix");
    if (m_rows == 1 && m_cols == 1) {
        return this->operator()(0,0);
    }
    double res {0};
    for (size_t j{0}; j<m_cols; j++){
        int sign = ((0+j) % 2 == 0) ? 1 : -1;
        double a_0j = this->operator()(0,j);
        Matrix minor_mat = this->minor(0,j);
        res += sign * a_0j * minor_mat.det();
    }
    return res;
}

Matrix Matrix::comatrix() const{
    assert((m_rows==m_cols) && "Must be square matrix");
    Matrix out(m_rows,m_cols);
    for (size_t i=0; i<m_rows; i++){
        for (size_t j=0; j<m_cols; j++){
            int sign = ((i+j)%2 == 0) ? 1 : -1;
            out.set(i, j, sign * this->minor(i,j).det());
        }
    }
    return out.transpose();
}


Matrix Matrix::inverse() const {
    assert((m_rows==m_cols) && "Must be square matrix");
    Matrix L = this->concat(Matrix::identity(m_rows),0);
    for (size_t row{0}; row<L.m_rows; row++){

        // find pivot
        auto find_pivot = [row, &L](){
            size_t pivot = row;
            double pivot_max = std::abs(L(row,row));
            for (size_t p=pivot+1; p<L.m_rows; p++){
                if (std::abs(L(p,row)) > pivot_max){
                    pivot_max = L(p,row);
                    pivot = p;
                }
            }
            return pivot;
        };
        size_t pivot = find_pivot();

        // std:: cout << "row: " << row << " - pivot: " << pivot << std::endl;

        // swap
        // [row,pivot,&L,row_values,row_pivot](){
        [row,pivot,&L](){
            if (row!=pivot){
                for (size_t col{0}; col<L.m_cols; col++){
                    std::swap(L(row,col),L(pivot,col));
                }
            }
        }();

        // std::cout << "Swap:" << std::endl;
        // std::cout << L << std::endl;

        double pivot_val = L(row,row);

        // normalize
        for (size_t col{0}; col<L.m_cols; col++){
            L.set(row, col, L(row,col)/pivot_val);
        }

        // std::cout << "pivot value: " << pivot_val << std::endl;
        // std::cout << "Normalize:" << std::endl;
        // std::cout << L << std::endl;

        // elimination
        for (size_t k{0}; k<L.m_rows; k++){
            if (k!=row){
                // Matrix row_k = L.get_row(k);
                // Matrix row_row = L.get_row(row);
            double factor = L(k, row);
                for (size_t col{0}; col<L.m_cols; col++){
                    // L.set(k, col, (row_k - factor*row_row)(0,col)); // this take so much time because of row matrix creation
                    L.set(k, col, L(k,col)-factor*L(row,col));
                }
            }
        }
        // std::cout << "Elimination:" << std::endl;
        // std::cout << L << std::endl << std::endl;
    }
    return L.slice({0,m_rows-1},{m_cols,m_cols*2-1});
}


Matrix Matrix::pow(const size_t power) const {
    // assert(((m_rows==m_cols) || (m_rows==1 && m_cols==1)) && "Invalid shape");
    if (m_rows==m_cols){
        Matrix mat = Matrix::identity(m_rows);
        for (size_t i=0; i<power; i++){
            mat = mat.mult(mat);
        }

        return mat;
    }
    else if (m_rows==1 || m_cols==1){
        Matrix mat(*this);
        for (size_t i=0; i<power; i++){
            mat = mat.dot(mat);
        }
        return mat;
    }
    assert(false && "Invalid axis");
    return Matrix();
}


double Matrix::sum() const {
    double res = 0;
    for (auto v: data){
        res += v;
    }
    return res;
}


double Matrix::mean() const {
    return this->sum() / m_rows*m_cols;
}
