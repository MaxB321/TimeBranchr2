#pragma once


// Windows Platform
#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <Windows.h>
    #include <ShlObj.h>
    #include <KnownFolders.h>
    #include <objbase.h>
#endif


// Std Libs
#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <random>


// External Libs
#include <json.hpp>
#include <uuid.h>
// ---- Qt Core ----
#include <QCoreApplication>
#include <QObject>
#include <QString>
#include <QDebug>
// ---- Qt Gui ----
#include <QColor>
#include <QFont>
#include <QIcon>
#include <QImage>
#include <QKeyEvent>
#include <QEvent>
#include <QMouseEvent>
#include <QCloseEvent>
#include <QResizeEvent>
#include <QPaintEvent>
#include <QAction>
#include <QKeySequence>
// ---- Qt Widgets ----
#include <QtWidgets>
