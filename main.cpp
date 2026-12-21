#include <QApplication>
#include <QWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QColor>
#include <QPalette>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 1. Create the main window container
    QWidget window;
    window.setWindowTitle("Greenhouse Data");
    window.resize(1540, 720);
    window.setStyleSheet("background-color: #3498dbi;");
    window.setAutoFillBackground(true);
    QPalette palette = window.palette();
    palette.setColor(QPalette::Window, QColor(52, 152, 219));
    window.setPalette(palette);

    // 2. Initialize the QTextEdit widget
    QTextEdit *textEdit1 = new QTextEdit(&window);
    QTextEdit *textEdit2 = new QTextEdit(&window);
    QTextEdit *textEdit3 = new QTextEdit(&window);
    QTextEdit *textEdit4 = new QTextEdit(&window);
//    textEdit->setPlaceholderText("Type your text or HTML here...");
    textEdit1->setFontPointSize(82);
    textEdit2->setFontPointSize(82);
    textEdit3->setFontPointSize(82);
    textEdit4->setFontPointSize(82);
    textEdit1->setTextColor(QColor(23,190,10));
    textEdit2->setTextColor(QColor(23,190,10));
    textEdit3->setTextColor(QColor(23,190,10));
    textEdit4->setTextColor(QColor(23,190,10));
    textEdit1->setText("GH1: 64.1  43.4");
    textEdit2->setText("GH3: 78.3  53.2");
    textEdit3->setText("GH4: 67.7  56.5");
    textEdit4->setText("HH1: 48.2  81.9");
    
    // Optional: Pre-populate with plain text or HTML
 //   textEdit->setHtml("<h1>Hello World!</h1><p>This is a <b>QTextEdit</b> example.</p>");

    // 3. Create a button to interact with the text edit
    QPushButton *button = new QPushButton("Show Plain Text", &window);

    // 1. Create a container widget
    QWidget* container = new QWidget();

    // 2. Set the background color on the container
    container->setStyleSheet("background-color: black;");

    // 3. Create your layout and assign it to the container
    QVBoxLayout* layout = new QVBoxLayout(container);
    // 4. Arrange widgets using a vertical layout
    QVBoxLayout *mlayout = new QVBoxLayout(&window);
    layout->addWidget(textEdit1);
    layout->addWidget(textEdit2);
    layout->addWidget(textEdit3);
    layout->addWidget(textEdit4);
    //layout->addWidget(button);
    mlayout->addWidget(container);

    // 5. Connect the button click signal to retrieve the text
    QObject::connect(button, &QPushButton::clicked, [textEdit1]() {
        // Retrieve content as plain text
        QString content = textEdit1->toPlainText();
        
        // Alternatively, use textEdit->toHtml() to get rich text format
        
        QMessageBox::information(nullptr, "Saved Text", content);
    });

    window.show();
    return app.exec();
}

