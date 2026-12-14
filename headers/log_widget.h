#pragma once 

#include "pch.h"
#include "user_data.h"
#include "user_settings.h"
#include "enums.h"
#include "util.h"


class LogWidget : public QObject
{
    Q_OBJECT

public:
    explicit LogWidget(QTreeWidget& uiTreeWidget, UserData& userDataStruct, UserSettings& userSettingsStruct);
    void AddLog(const uint32_t& seconds, std::string& categoryId);
    void ClearLogView();
    void DeleteLog();
    void DisplayLogs(const std::string& categoryId);
    void DisplayLogsAscending(const std::string& categoryId);
    void DisplayLogsDescending(const std::string& categoryId);
    void GetDatetime();
    std::string GetTimedCategoryId();
    void InitLogTree();
    bool LogsDisplayed();
    void LoadLogs();
    void SetTimedCategoryId(std::string& categoryId);

public slots:
    void DisplayLogsSlot(const QString& categoryId);


private:
    std::string m_timedCategoryId{};
    QTreeWidget& m_uiTreeWidget;
    UserData& m_userData;
    UserSettings& m_userSettings;


protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

};
