#include<iostream>
#include "matrix.h"

#include <cassert>

const double PI = 3.14159265359;

int main(){

    Matrix mat(2,2);
    std::cout << "mat:\n" << mat << std::endl << std::endl;

    mat.set(0,0,2);
    mat += PI;
    std::cout << "mat + 2.7:\n" << mat << std::endl << std::endl;

    mat *= -2;
    std::cout << "(mat + 2.7)*2:\n" << mat << std::endl << std::endl;

    Matrix mat2(mat);
    std::cout << "mat copy construction:\n" << mat2 << std::endl << std::endl;

    Matrix id = Matrix::identity(4);
    std::cout << "Identity:\n" << id << std::endl << std::endl;

    Matrix ones = Matrix::ones(4);
    std::cout << "Ones:\n" << ones << std::endl << std::endl;

    mat2 = mat;
    std::cout << "mat2:\n" << mat2 << std::endl << std::endl;

    Matrix row1 = mat2.get_row(0);
    std::cout << "row1:\n" << row1 << std::endl << std::endl;
    Matrix row2 = mat2.get_row(1);
    std::cout << "row2:\n" << row2 << std::endl << std::endl;

    Matrix col1 = mat2.get_col(0);
    std::cout << "col1:\n" << col1 << std::endl << std::endl;
    Matrix col2 = mat2.get_col(1);
    std::cout << "col2:\n" << col2 << std::endl << std::endl;

    std::cout << "row1.dot(row2):\n" << row1.dot(row2) << std::endl << std::endl;

    std::cout << "col1.mul(row1):\n" << col1.mult(row1) << std::endl << std::endl;

    std::cout << "col1.mul(row1).transpose():\n" << col1.mult(row1).transpose() << std::endl << std::endl;

    std::cout << std::endl << "Matrix concat: axis=0" << std::endl;
    Matrix m1(3,2,{1,2,3,4,5,6});
    Matrix m2(3,4,{7,8,9,10,11,12,13,14,15,16,17,18});
    std::cout << m1 << std::endl;
    std::cout << m2 << std::endl;
    Matrix m3 = m1.concat(m2, 0);
    std::cout << m3 << std::endl;

    std::cout << std::endl << "Matrix concat: axis=1" << std::endl;
    Matrix m4(2,3,{1,2,3,4,5,6});
    Matrix m5(4,3,{7,8,9,10,11,12,13,14,15,16,17,18});
    std::cout << m4 << std::endl;
    std::cout << m5 << std::endl;
    Matrix m6 = m4.concat(m5, 1);
    std::cout << m6 << std::endl;

    std::cout << std::endl << "Matrix reshape:" << std::endl;
    std::cout << m6 << std::endl;
    std::cout << "shape: " << m6.shape() << std::endl;
    Matrix m7 = m6.reshape(2,9);
    std::cout << m7 << std::endl;
    std::cout << "new shape: " << m7.shape() << std::endl;

    std::cout << std::endl << "Matrix slice:" << std::endl;
    std::cout << m3 << std::endl;
    std::cout << "shape: " << m3.shape() << std::endl;
    Matrix m8 = m3.slice({0,3,2},{0,4,3});
    std::cout << m8 << std::endl;
    std::cout << "new shape: " << m8.shape() << std::endl;

    std::cout << std::endl << "Matrix minor:" << std::endl;
    Matrix m9(3,3,{1,2,3,4,5,6,7,8,9});
    std::cout << m9 << std::endl;
    std::cout << m9.minor(0,1) << std::endl;
    std::cout << m9.minor(2,0) << std::endl;

    
    std::cout << std::endl << "Determinant:" << std::endl;
    Matrix m10(3,3,{1.5,2.0,3.2,0.5,1.1,4.0,5.0,6.3,0.7});
    std::cout << m10 << std::endl;
    std::cout << "det is: " << m10.det() << std::endl;

    std::cout << std::endl << "Matrix comatrix:" << std::endl;
    std::cout << m10 << std::endl;
    std::cout << "comatrix:" << std::endl;
    Matrix m10_comat = m10.comatrix();
    std::cout << m10_comat << std::endl;
    std::cout << "matrix * comatrix:" << std::endl;
    std::cout << m10.mult(m10_comat) << std::endl;

    std::cout << std::endl << "Matrix inverse:" << std::endl;
    std::cout << m10 << std::endl;
    std::cout << "inverse:" << std::endl;
    Matrix m10_inv = m10.inverse();
    std::cout << m10_inv<< std::endl;
    std::cout << "matrix * inverse:" << std::endl;
    std::cout << m10.mult(m10_inv) << std::endl;


    return 0;
}
