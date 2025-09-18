#include "edituserdialog.h"
#include "ui_edituserdialog.h"
#include "util.h"
#include "zdlplayer.h"
EditUserDialog::EditUserDialog(QWidget *parent, const QString& text)
    : QDialog(parent)
    , ui(new Ui::EditUserDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    ui->titleLabel->setText(text);
    // 移动窗口的位置，让其与zdlplayer的左上角对其

    auto zdlplayer = ZDLPlayer::getInstance();
    this->move(zdlplayer->mapToGlobal(QPoint(0, 0)));

    // 对手机记号进行限制
    QRegularExpression regexp("^1\\d{10}$");
    QValidator* validator = new QRegularExpressionValidator(regexp, this);
    ui->phoneEdit->setValidator(validator);

    // 设置管理用户
    ui->roleComboBox->addItem("平台管理员");
    ui->roleComboBox->setCurrentIndex(0);

    // 编辑框内容改变
    connect(ui->commentTextEdit, &QPlainTextEdit::textChanged, this, [this](){
        auto str = ui->commentTextEdit->toPlainText();
        int wordCount = str.length();
        if (wordCount > 10)
        {
            wordCount = 10;
            ui->commentTextEdit->setPlainText(str.mid(0, 10));
        }
        ui->wordCount->setText(QString::number(wordCount) + "/10");

        auto textCursor = ui->commentTextEdit->textCursor();
        textCursor.movePosition(QTextCursor::End, QTextCursor::MoveAnchor);
        ui->commentTextEdit->setTextCursor(textCursor);
    });
    connect(ui->submitBtn, &QPushButton::clicked, this, &EditUserDialog::onSubmitBtnClicked);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &EditUserDialog::onCancelBtnClicked);
}

EditUserDialog::~EditUserDialog()
{
    delete ui;
}

void EditUserDialog::onSubmitBtnClicked()
{
    LOG() << ui->titleLabel->text() << "窗口意见按钮已经按下!!!";
}

void EditUserDialog::onCancelBtnClicked()
{
    close();
}
