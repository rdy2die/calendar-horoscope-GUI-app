#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

enum class Calendar {
    kEastern,
    kTibetan,
    kZoroastrian
};

enum class Horoscope {
    kZodiac,
    kDruid
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_le_year_textChanged();
    void on_rb_eastern_toggled();
    void on_rb_tibetan_toggled();
    void on_rb_zoroastrian_toggled();
    void on_cb_is_date_toggled();
    void on_rb_zodiac_toggled();
    void on_rb_druid_toggled();
    void on_sb_day_valueChanged(int);
    void on_cb_month_currentIndexChanged(int);

    void MakeMagic();

    void MakeEasternHoroscope(int year);
    void MakeTibetanHoroscope(int year);
    void MakeZoroastrianHoroscope(int year);
    void MakeZodiacHoroscope(int day, int month);
    void MakeDruidHoroscope(int day, int month);

private:
    Ui::MainWindow *ui;
    Calendar calendar_ = Calendar::kEastern;
    Horoscope horoscope_ = Horoscope::kZodiac;
};
#endif // MAINWINDOW_H
