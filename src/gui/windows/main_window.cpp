#include "pch.h"
#include "main_window.h"



MainWindow::MainWindow(UserData& userDataStruct, UserSettings& userSettingsStruct)
{
    setupUi(this);
    resize(1280, 720);
    setIconSize(QSize(25, 25));

    m_pTimerWidget = new TimerWidget(*timerLabel, *pauseLabel);
    m_pCategoryWidget = new CategoryWidget(*categoryTreeWidget, userDataStruct, userSettingsStruct);
    m_pLogWidget = new LogWidget(*logTreeWidget, userDataStruct, userSettingsStruct);
    m_pToolbarWidget = new ToolbarWidget(*this);
    addToolBar(m_pToolbarWidget);

    connect(m_pCategoryWidget, &CategoryWidget::CategorySelected, m_pLogWidget, &LogWidget::DisplayLogsSlot);

    connect(m_pToolbarWidget, &ToolbarWidget::NewCategoryClicked, m_pCategoryWidget, &CategoryWidget::AddCategory);
    connect(m_pToolbarWidget, &ToolbarWidget::DeleteCategoryClicked, m_pCategoryWidget, &CategoryWidget::DeleteSelectedCategory);
    connect(m_pToolbarWidget, &ToolbarWidget::StartClicked, this, &MainWindow::StartTimer);
    connect(m_pToolbarWidget, &ToolbarWidget::PauseClicked, m_pTimerWidget, &TimerWidget::PauseTimer);
    connect(m_pToolbarWidget, &ToolbarWidget::StopClicked, this, &MainWindow::StopTimer);
}


// Toolbar
void MainWindow::StartTimer()
{
    if (m_pCategoryWidget->IsCurCategorySelected())
    {
        QTreeWidgetItem* item = m_pCategoryWidget->GetSelectedCategory();
        m_pTimerWidget->StartTimer();
        std::string categoryId = m_pCategoryWidget->GetCategoryId(item);
        m_pLogWidget->SetTimedCategoryId(categoryId);
    }
}

void MainWindow::StopTimer()
{
    m_pTimerWidget->StopTimer();
    
    std::string categoryId = m_pCategoryWidget->GetCategoryId(m_pCategoryWidget->GetSelectedCategory());
    m_pLogWidget->AddLog(m_pTimerWidget->GetSeconds(), categoryId);
}
