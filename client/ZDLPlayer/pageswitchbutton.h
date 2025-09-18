#ifndef PAGESWITCHBUTTON_H
#define PAGESWITCHBUTTON_H
#include <QPushButton>
#include <QLabel>

class PageSwitchButton : public QPushButton
{
    Q_OBJECT
public:
    explicit PageSwitchButton(QWidget *parent = nullptr);

    void setImageAndText(const QString& imagePath, const QString& text, int pageId);
    void setTextColor(const QString& textColor);
    int getId() const {return pageId;}

    void setImage(const QString& iamgePath);
private:
    void mousePressEvent(QMouseEvent* event);
private:
    QLabel* btnImage;
    QLabel* btnTitle;

    int pageId;
signals:
    void switchPage(int pageId);
};

#endif // PAGESWITCHBUTTON_H
