#include "pch.h"
#include "toolbar_widget.h"

ToolbarWidget::ToolbarWidget(QWidget& parent)
    : QToolBar(&parent)
{
    setMovable(false);
    setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);
    setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);

    m_pNewCategoryButton = new QAction(QIcon(":/icons/plus32.png"), "New Category", this);
    m_pNewCategoryButton->setStatusTip("Creates New Category");
    addAction(m_pNewCategoryButton);

    m_pDeleteCategoryButton = new QAction(QIcon(":/icons/minus32.png"), "Delete Category", this);
    m_pDeleteCategoryButton->setStatusTip("Deletes Selected Category");
    addAction(m_pDeleteCategoryButton);
    
    m_pStartButton = new QAction(QIcon(":/icons/play.png"), "Start", this);
    m_pStartButton->setStatusTip("Start Timer");
    addAction(m_pStartButton);

    m_pPauseButton = new QAction(QIcon(":/icons/pause.png"), "Pause/Resume", this);
    m_pPauseButton->setStatusTip("Pause or Resume Timer");
    addAction(m_pPauseButton);

    m_pStopButton = new QAction(QIcon(":/icons/stop.png"), "Stop", this);
    m_pStopButton->setStatusTip("Stop Timer");
    addAction(m_pStopButton);
    

    connect(m_pNewCategoryButton, &QAction::triggered, this, &ToolbarWidget::NewCategoryClicked);
    connect(m_pDeleteCategoryButton, &QAction::triggered, this, &ToolbarWidget::DeleteCategoryClicked);
    connect(m_pStartButton, &QAction::triggered, this, &ToolbarWidget::StartClicked);
    connect(m_pPauseButton, &QAction::triggered, this, &ToolbarWidget::PauseClicked);
    connect(m_pStopButton, &QAction::triggered, this, &ToolbarWidget::StopClicked);

}
