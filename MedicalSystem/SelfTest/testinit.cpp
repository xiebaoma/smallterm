#include "testinit.h"
#include "healthanalysisdialog.h"
TestInit::TestInit() {
    // 直接创建并显示健康分析对话框
    HealthAnalysisDialog* dialog = new HealthAnalysisDialog();
    dialog->show();
}
