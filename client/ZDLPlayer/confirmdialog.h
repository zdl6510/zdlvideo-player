#ifndef CONFIRMDIALOG_H
#define CONFIRMDIALOG_H

#include <QWidget>
#include <QDialog>
#include "zdlplayer.h"
#include <QLabel>
#include <QPushButton>
class ConfirmDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ConfirmDialog(QWidget *parent = nullptr);
    bool isConfirm()const;
    void setText(const QString& text);
private:
    bool Confirm = false;
    QLabel* textLabel;
signals:
};

#endif // CONFIRMDIALOG_H
