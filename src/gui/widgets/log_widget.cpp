#include "pch.h"
#include "log_widget.h"


LogWidget::LogWidget(QTreeWidget& uiTreeWidget, UserData& userDataStruct, UserSettings& userSettingsStruct)
    : m_uiTreeWidget(uiTreeWidget), m_userData(userDataStruct), m_userSettings(userSettingsStruct)
{
    uiTreeWidget.viewport()->installEventFilter(this);
    InitLogTree();

}

void LogWidget::AddLog(const uint32_t& seconds, std::string& categoryId)
{
    if (seconds == 0)
        return;

    std::chrono::system_clock::time_point curDateTime = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    m_userData.logs[m_timedCategoryId].push_back(seconds);
    m_userData.logsDatetime[m_timedCategoryId].push_back(curDateTime);

    DisplayLogs(categoryId);
    
    // self.log_added.emit(self._category_id)
}

void LogWidget::ClearLogView()
{

}

void LogWidget::DeleteLog()
{

}

void LogWidget::DisplayLogs(const std::string& categoryId)
{
    QTreeWidgetItem& curItem = *m_userData.categoryItemMap[categoryId];

    std::string curItemName = curItem.text(0).toStdString();
    QTreeWidgetItem* header = m_uiTreeWidget.headerItem();
    std::string text = std::format("Logs - {}", curItemName);
    header->setText(0, QString::fromStdString(text));

    if (m_userSettings.m_logSortAscending)
        DisplayLogsAscending(categoryId);
    else
        DisplayLogsDescending(categoryId);
}

void LogWidget::DisplayLogsAscending(const std::string& categoryId)
{
    m_uiTreeWidget.clear();
    
    auto logsIt = m_userData.logs.find(categoryId);
    auto datesIt = m_userData.logsDatetime.find(categoryId);
    if (logsIt == m_userData.logs.end() || datesIt == m_userData.logsDatetime.end())
        return;

    const std::vector<int>& logsVec = logsIt->second;
    const std::vector<std::chrono::system_clock::time_point>& datesVec = datesIt->second;
    const size_t count = std::min(logsVec.size(), datesVec.size());

    // iterate oldest -> newest
    for (uint64_t i{0}; i < count; ++i)
    {
        const int val = logsVec[i];
        const int s = val % 60;
        const int m = (val % 3600) / 60;
        const int h = val / 3600;
        const std::string logStr = std::format("{:02}:{:02}:{:02}", h, m, s);

        // datetime string (local time)
        const auto secs = std::chrono::floor<std::chrono::seconds>(datesVec[i]);
        const std::chrono::zoned_time local{std::chrono::current_zone(), secs};
        const std::string dateStr = std::format("{:%Y-%m-%d %H:%M:%S}", local);

        QTreeWidgetItem* newLog = new QTreeWidgetItem(&m_uiTreeWidget);
        newLog->setText(0, QString::fromStdString(logStr));
        newLog->setText(1, QString::fromStdString(dateStr));
        newLog->setData(1, Qt::ItemDataRole::UserRole, QVariant::fromValue<qint64>(secs.time_since_epoch().count()));
    }
}

void LogWidget::DisplayLogsDescending(const std::string& categoryId)
{
    m_uiTreeWidget.clear();
    
    auto logsIt = m_userData.logs.find(categoryId);
    auto datesIt = m_userData.logsDatetime.find(categoryId);
    if (logsIt == m_userData.logs.end() || datesIt == m_userData.logsDatetime.end())
        return;

    const std::vector<int>& logsVec = logsIt->second;
    const std::vector<std::chrono::system_clock::time_point>& datesVec = datesIt->second;
    const size_t count = std::min(logsVec.size(), datesVec.size());

    // iterate newest -> oldest
    for (uint64_t i{count}; i-- > 0;)
    {
        const int val = logsVec[i];
        const int s = val % 60;
        const int m = (val % 3600) / 60;
        const int h = val / 3600;
        const std::string logStr = std::format("{:02}:{:02}:{:02}", h, m, s);

        // datetime string (local time)
        const auto secs = std::chrono::floor<std::chrono::seconds>(datesVec[i]);
        const std::chrono::zoned_time local{std::chrono::current_zone(), secs};
        const std::string dateStr = std::format("{:%Y-%m-%d %H:%M:%S}", local);

        QTreeWidgetItem* newLog = new QTreeWidgetItem(&m_uiTreeWidget);
        newLog->setText(0, QString::fromStdString(logStr));
        newLog->setText(1, QString::fromStdString(dateStr));
        newLog->setData(1, Qt::ItemDataRole::UserRole, QVariant::fromValue<qint64>(secs.time_since_epoch().count()));
    }
}

void LogWidget::DisplayLogsSlot(const QString& categoryId)
{
    DisplayLogs(categoryId.toStdString());
}

void LogWidget::GetDatetime()
{

}

std::string LogWidget::GetTimedCategoryId()
{
    return m_timedCategoryId;
}

void LogWidget::InitLogTree()
{
    QHeaderView* header = m_uiTreeWidget.header();
    header->setStretchLastSection(false);
    header->setSectionResizeMode(0, header->ResizeMode::Stretch);
    header->setSectionResizeMode(1, header->ResizeMode::Custom);
    m_uiTreeWidget.setColumnWidth(1, 125);
}

bool LogWidget::LogsDisplayed()
{
    return true;
}

void LogWidget::LoadLogs()
{

}

void LogWidget::SetTimedCategoryId(std::string& categoryId)
{
    m_timedCategoryId = categoryId;
}


// OVERRIDES

// enables deselect widget capability
bool LogWidget::eventFilter(QObject* object, QEvent* event)
{
    if (object == m_uiTreeWidget.viewport() && event->type() == QEvent::MouseButtonPress) {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);

        if (!m_uiTreeWidget.itemAt(mouseEvent->position().toPoint()))
            m_uiTreeWidget.clearSelection();
    }

    return false;
}
