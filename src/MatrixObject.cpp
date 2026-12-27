#include <QMessageBox>

#include <exception>
#include <memory>

#include <LMatrix.h>
#include "MatrixObject.h"
#include "MatrixWidget.h"

MatrixObject::MatrixObject( QObject* parent )
    : QObject( parent ) {}

MatrixObject::~MatrixObject() {
}

QWidget* MatrixObject::GUIMatrixInit( QWidget* parent, Qt::WindowFlags flags ) {
    MatrixWidget *matrW = new MatrixWidget( parent, flags );
    QObject::connect( matrW, &MatrixWidget::sendMatrices, this, &MatrixObject::calcSolution );
    QObject::connect( this, &MatrixObject::sendMatrResult, matrW, &MatrixWidget::viewMatrixRes );
    emit sendWidget( matrW );
    return matrW;
}

void MatrixObject::calcSolution(LMatrix* matrA, LMatrix* matrB, int matrOp) {
    if( matrA == nullptr || matrB == nullptr || matrOp < 0 )
        return;

    std::unique_ptr<LMatrix> matrC;
    try {
        switch( static_cast<MatrixOper>(matrOp) ) {
            case MatrixOper::Matrix_ADD:
                matrC = std::make_unique<LMatrix>(*matrA);
                *matrC += *matrB;
                break;
            case MatrixOper::Matrix_SUB:
                matrC = std::make_unique<LMatrix>(*matrA);
                *matrC -= *matrB;
                break;
            case MatrixOper::Matrix_MULT:
                matrC = std::make_unique<LMatrix>(*matrA);
                *matrC *= *matrB;
                break;
            case MatrixOper::Matrix_SOLVE: {
                matrC = std::make_unique<LMatrix>(*matrB);
                LMatrix matrAW(*matrA);
                matrAW.linearSolve( *matrC );
                break;
            }
            default:
                return;
        }
    }
    catch( const std::exception& e ) {
        QMessageBox::warning( qobject_cast<QWidget*>(sender()),
                              tr("Calculation failed"),
                              QString::fromUtf8( e.what() ) );
        return;
    }

    emit sendMatrResult( matrC.get() );
}
