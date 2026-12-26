#include <algorithm>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>

#include <cblas.h>
#include <lapacke.h>
#include "LMatrix.h"

using std::endl;
using std::string;
using std::stringstream;
using std::range_error;
using std::out_of_range;
using std::setprecision;
using std::setw;

LMatrix::LMatrix(int n, int m, double* values)
    : m_nRows(n),
      m_nColumns(m),
      m_values((n > 0 && m > 0) ? static_cast<size_t>(n) * m : 0, 0.0) {
    if (values != nullptr && n > 0 && m > 0) {
        std::copy(values, values + static_cast<size_t>(n) * m, m_values.begin());
    }
}

LMatrix::LMatrix(const LMatrix& M) = default;

LMatrix::LMatrix(LMatrix&& M)
    : m_nRows(M.m_nRows),
      m_nColumns(M.m_nColumns),
      m_values(std::move(M.m_values)) {
    M.m_nRows = 0;
    M.m_nColumns = 0;
}

LMatrix& LMatrix::operator=(const LMatrix& M) = default;

LMatrix& LMatrix::operator=(LMatrix&& M) {
    if (this != &M) {
        m_nRows = M.m_nRows;
        m_nColumns = M.m_nColumns;
        m_values = std::move(M.m_values);
        M.m_nRows = 0;
        M.m_nColumns = 0;
    }
    return *this;
}

LMatrix::~LMatrix() = default;

double& LMatrix::operator()(int i, int j) {
    if (i < 0 || i >= m_nRows || j < 0 || j >= m_nColumns) {
        stringstream err_str;
        err_str << __PRETTY_FUNCTION__ << " Invalid matrix indices";
        throw out_of_range(err_str.str());
    }
    return m_values[static_cast<size_t>(i) * m_nColumns + j];
}

const double& LMatrix::operator()(int i, int j) const {
    if (i < 0 || i >= m_nRows || j < 0 || j >= m_nColumns) {
        stringstream err_str;
        err_str << __PRETTY_FUNCTION__ << " Invalid matrix indices";
        throw out_of_range(err_str.str());
    }
    return m_values[static_cast<size_t>(i) * m_nColumns + j];
}

const double* LMatrix::getAddr(int i, int j) const {
    if (i < 0 || i >= m_nRows || j < 0 || j >= m_nColumns) {
        stringstream err_str;
        err_str << __PRETTY_FUNCTION__ << " Invalid matrix indices "
                << i << " of " << m_nRows << " " << j << " of " << m_nColumns;
        throw out_of_range(err_str.str());
    }
    return m_values.data() + static_cast<size_t>(i) * m_nColumns + j;
}

int LMatrix::rowCount() const {
    return m_nRows;
}

int LMatrix::columnCount() const {
    return m_nColumns;
}

LMatrix& LMatrix::operator+=(const LMatrix& M) {
    if (m_nRows != M.m_nRows || m_nColumns != M.m_nColumns)
        throw range_error("Invalid matrix sizes");

    int nn = m_nRows * m_nColumns;
    if (nn > 0)
        cblas_daxpy(nn, 1.0, M.m_values.data(), 1, m_values.data(), 1);
    return *this;
}

LMatrix& LMatrix::operator-=(const LMatrix& M) {
    if (m_nRows != M.m_nRows || m_nColumns != M.m_nColumns)
        throw range_error("Invalid matrix sizes");

    int nn = m_nRows * m_nColumns;
    if (nn > 0)
        cblas_daxpy(nn, -1.0, M.m_values.data(), 1, m_values.data(), 1);
    return *this;
}

LMatrix& LMatrix::operator*=(const LMatrix& M) {
    if (M.m_nRows != m_nColumns)
        throw range_error("Invalid matrix sizes");

    vector<double> tvals(static_cast<size_t>(m_nRows) * M.m_nColumns, 0.0);
    if (m_nRows > 0 && M.m_nColumns > 0 && m_nColumns > 0) {
        cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                    m_nRows, M.m_nColumns, m_nColumns,
                    1.0, m_values.data(), m_nColumns,
                    M.m_values.data(), M.m_nColumns,
                    0.0, tvals.data(), M.m_nColumns);
    }
    m_nColumns = M.m_nColumns;
    m_values = std::move(tvals);
    return *this;
}

LMatrix& LMatrix::linearSolve(LMatrix& X) {
    if (m_nRows != m_nColumns || m_nRows != X.m_nRows)
        throw range_error("Invalid matrix sizes");

    vector<lapack_int> ipiv(m_nRows);
    lapack_int info = LAPACKE_dgesv(LAPACK_ROW_MAJOR, m_nRows, X.m_nColumns,
                                    m_values.data(), m_nColumns,
                                    ipiv.data(), X.m_values.data(), X.m_nColumns);
    if (info != 0)
        throw range_error("LAPACKE_dgesv failed");
    return X;
}

const double* LMatrix::getValues() const {
    return m_values.data();
}

const vector<double>& LMatrix::getMatrValues() const {
    return m_values;
}

void LMatrix::insertRow(int nr) {
    if (nr < 0 || nr > m_nRows)
        return;

    if (m_nColumns == 0)
        m_nColumns = 1;

    m_values.insert(m_values.begin() + static_cast<ptrdiff_t>(nr) * m_nColumns,
                    m_nColumns, 0.0);
    ++m_nRows;
}

void LMatrix::removeRow(int nr) {
    if (nr < 0 || nr >= m_nRows)
        return;

    auto first = m_values.begin() + static_cast<ptrdiff_t>(nr) * m_nColumns;
    m_values.erase(first, first + m_nColumns);
    --m_nRows;
    if (m_nRows == 0)
        m_nColumns = 0;
}

void LMatrix::insertColumn(int nc) {
    if (nc < 0 || nc > m_nColumns)
        return;

    if (m_nRows == 0)
        m_nRows = 1;

    int newCols = m_nColumns + 1;
    vector<double> next(static_cast<size_t>(m_nRows) * newCols, 0.0);

    for (int i = 0; i < m_nRows; ++i) {
        auto srcRow = m_values.begin() + static_cast<ptrdiff_t>(i) * m_nColumns;
        auto dstRow = next.begin() + static_cast<ptrdiff_t>(i) * newCols;
        std::copy(srcRow, srcRow + nc, dstRow);
        std::copy(srcRow + nc, srcRow + m_nColumns, dstRow + nc + 1);
    }

    m_values = std::move(next);
    m_nColumns = newCols;
}

void LMatrix::removeColumn(int nc) {
    if (nc < 0 || nc >= m_nColumns)
        return;

    int newCols = m_nColumns - 1;
    vector<double> next(static_cast<size_t>(m_nRows) * newCols);

    for (int i = 0; i < m_nRows; ++i) {
        auto srcRow = m_values.begin() + static_cast<ptrdiff_t>(i) * m_nColumns;
        auto dstRow = next.begin() + static_cast<ptrdiff_t>(i) * newCols;
        std::copy(srcRow, srcRow + nc, dstRow);
        std::copy(srcRow + nc + 1, srcRow + m_nColumns, dstRow + nc);
    }

    m_values = std::move(next);
    m_nColumns = newCols;
    if (m_nColumns == 0)
        m_nRows = 0;
}

ostream& operator<<(ostream& f, const LMatrix& M) {
    for (int i = 0; i < M.rowCount(); i++) {
        stringstream mrowStr;
        for (int j = 0; j < M.columnCount(); j++)
            mrowStr << setw(5) << setprecision(3) << M(i, j)
                    << (j < M.columnCount() - 1 ? " " : "");
        f << mrowStr.str() << endl;
    }
    return f;
}
