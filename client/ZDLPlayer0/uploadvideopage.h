#ifndef UPLOADVIDEOPAGE_H
#define UPLOADVIDEOPAGE_H

#include <QWidget>
#include "./model/datacenter.h"
namespace Ui {
class UploadVideoPage;
}

class UploadVideoPage : public QWidget
{
    Q_OBJECT

public:
    explicit UploadVideoPage(QWidget *parent = nullptr);
    ~UploadVideoPage();
private slots:
    void onCommitBtnClicked();
    void onLineEditTextChanged(const QString& text);
    void onPlainEditTextChanged();
    void onChangeBtnClicked();

    // qComboBox 中的选项发生变化对应的槽函数
    void onUpdataTags(const QString&);
private:
    void addTagsByKind(const QString& kind);
private:
    Ui::UploadVideoPage *ui;
signals:
    void switchMyselfPage(int pageId);
};

#endif // UPLOADVIDEOPAGE_H
