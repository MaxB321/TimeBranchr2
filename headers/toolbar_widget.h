#pragma once 

#include "pch.h"


class ToolbarWidget : public QToolBar
{
    Q_OBJECT

public:
    explicit ToolbarWidget(QWidget& parent);

    QAction* m_pNewCategoryButton{nullptr};
    QAction* m_pDeleteCategoryButton{nullptr};
    QAction* m_pStartButton{nullptr};
    QAction* m_pPauseButton{nullptr};
    QAction* m_pStopButton{nullptr};

signals:
    void NewCategoryClicked();
    void DeleteCategoryClicked();    
    void StartClicked();
    void PauseClicked();
    void StopClicked();

};
