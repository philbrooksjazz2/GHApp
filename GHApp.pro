
QT += widgets
requires(qtConfig(combobox))

HEADERS     = Worker.h \
              MainWindow.h
SOURCES     = main.cpp \
              Worker.cpp \
	      MainWindow.cpp
LIBS += -L../GHLib -lghcom
# install
target.path = /home/pmb/sandbox1/GHApp
INSTALLS += target
