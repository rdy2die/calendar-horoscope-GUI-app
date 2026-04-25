#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>
#include "magic_horoscope.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->le_year->setValidator(new QIntValidator(0, 9999, this)); // валидатор для ввода года

    ui->rb_eastern->setChecked(true); // выбираем календарь по умолчанию при запуске программы

    ui->gb_horoscope->setEnabled(false);
    ui->sb_day->setEnabled(false);
    ui->cb_month->setEnabled(false);
    ui->lbl_horoscope->setText("Ввод даты отключён");

    connect(ui->le_year, &QLineEdit::textChanged, this, &MainWindow::on_le_year_textChanged);

    connect(ui->rb_eastern, &QRadioButton::toggled, this, &MainWindow::on_rb_eastern_toggled);
    connect(ui->rb_tibetan, &QRadioButton::toggled, this, &MainWindow::on_rb_tibetan_toggled);
    connect(ui->rb_zoroastrian, &QRadioButton::toggled, this, &MainWindow::on_rb_zoroastrian_toggled);

    connect(ui->cb_is_date, &QCheckBox::toggled, this, &MainWindow::on_cb_is_date_toggled);

    connect(ui->rb_zodiac, &QRadioButton::toggled, this, &MainWindow::on_rb_zodiac_toggled);
    connect(ui->rb_druid, &QRadioButton::toggled, this, &MainWindow::on_rb_druid_toggled);

    connect(ui->sb_day, qOverload<int>(&QSpinBox::valueChanged),
            this, &MainWindow::on_sb_day_valueChanged);

    connect(ui->cb_month, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &MainWindow::on_cb_month_currentIndexChanged);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::MakeMagic() {
    if (!ui->le_year->text().isEmpty()) {
        bool ok;
        int year = ui->le_year->text().toInt(&ok);
        if (ok) {
            if (calendar_ == Calendar::kEastern) {
                MakeEasternHoroscope(year);
            } else if (calendar_ == Calendar::kTibetan) {
                MakeTibetanHoroscope(year);
            } else {
                MakeZoroastrianHoroscope(year);
            }
        } else {
            ui->lbl_calendar->setText("Введите год");
            return;
        }
    }

    if (ui->cb_is_date->isChecked()) {
        int month = ui->cb_month->currentIndex() + 1;
        int day = ui->sb_day->value();
        if (horoscope_ == Horoscope::kZodiac) {
            MakeZodiacHoroscope(day, month);
        } else {
            MakeDruidHoroscope(day, month);
        }
    }
}


void MainWindow::MakeEasternHoroscope(int year) {
    ui->lbl_calendar->setText(QString::number(year) +  " — это год " + GetAnimalForEasternCalendar(year) + "." + " Стихия/цвет — " + GetElementForEasternCalendar(year));

}

void MainWindow::MakeTibetanHoroscope(int year) {
    ui->lbl_calendar->setText(QString::number(year) + " — это год " + GetAnimalForTibetanCalendar(year));

}

void MainWindow::MakeZoroastrianHoroscope(int year) {
    ui->lbl_calendar->setText(QString::number(year) + " — это год " + GetAnimalForZoroastrianCalendar(year));

}

void MainWindow::MakeZodiacHoroscope(int day, int month) {
    if (GetZodiac(day, month, ui->le_year->text().toInt()) == "") {
        ui->lbl_horoscope->setText("Такой даты не существует");
    } else {
        ui->lbl_horoscope->setText(QString("%1.%2").arg(day, 2, 10, QChar('0')).arg(month, 2, 10, QChar('0')) + " — ваш знак зодиака " + GetZodiac(day, month, ui->le_year->text().toInt()) + " по зодиакальному гороскопу");
    }
}

void MainWindow::MakeDruidHoroscope(int day, int month) {
    if (GetTree(day, month, ui->le_year->text().toInt()) == "") {
        ui->lbl_calendar->setText("Такой даты не существует");
    } else {
        ui->lbl_horoscope->setText(QString("%1.%2").arg(day, 2, 10, QChar('0')).arg(month, 2, 10, QChar('0')) + " — ваше тотемное дерево " + GetTree(day, month, ui->le_year->text().toInt()) + " по гороскопу друидов");
    }
}


void MainWindow::on_le_year_textChanged() {
    MakeMagic();
}

void MainWindow::on_rb_eastern_toggled() {
    if (ui->rb_eastern->isChecked()) {
        calendar_ = Calendar::kEastern;
        MakeMagic();
    }
}

void MainWindow::on_rb_tibetan_toggled() {
    if (ui->rb_tibetan->isChecked()) {
        calendar_ = Calendar::kTibetan;
        MakeMagic();
    }
}

void MainWindow::on_rb_zoroastrian_toggled() {
    if (ui->rb_zoroastrian->isChecked()) {
        calendar_ = Calendar::kZoroastrian;
        MakeMagic();
    }
}

void MainWindow::on_cb_is_date_toggled() {
    if (ui->cb_is_date->isChecked()) {
        ui->gb_horoscope->setEnabled(true);
        ui->sb_day->setEnabled(true);
        ui->cb_month->setEnabled(true);

        ui->sb_day->setValue(1);
        ui->cb_month->setCurrentIndex(1);
        MakeMagic();
    } else {
        ui->gb_horoscope->setEnabled(false);
        ui->sb_day->setEnabled(false);
        ui->cb_month->setEnabled(false);
        ui->rb_zodiac->setChecked(true);

        ui->lbl_horoscope->setText("Ввод даты отключён");

    }
}

void MainWindow::on_rb_zodiac_toggled() {
    if (ui->rb_zodiac->isChecked()) {
        horoscope_ = Horoscope::kZodiac;
        MakeMagic();
    }
}

void MainWindow::on_rb_druid_toggled() {
    if (ui->rb_druid->isChecked()) {
        horoscope_ = Horoscope::kDruid;
        MakeMagic();
    }
}

void MainWindow::on_sb_day_valueChanged(int) {
    MakeMagic();
}

void MainWindow::on_cb_month_currentIndexChanged(int) {
    MakeMagic();
}
