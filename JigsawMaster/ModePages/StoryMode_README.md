# 选关模式剧情系统使用说明

## 功能概述

这是一个完整的选关模式剧情系统，包含以下功能：
- 5个章节的剧情显示
- 鼠标点击切换剧情文本
- 淡入淡出动画效果
- 对话框式UI界面
- 背景图片显示
- 剧情完成后自动跳转到拼图游戏

## 文件结构

### 核心文件
- `storymode.h` - 剧情模式头文件
- `storymode.cpp` - 剧情模式源文件
- `storymode.ui` - 剧情模式UI文件

### 连接文件
- `challengemode.h` - 选关模式头文件（已修改）
- `challengemode.cpp` - 选关模式源文件（已修改）

## 使用方法

### 1. 修改剧情文本

在 `storymode.cpp` 文件中，找到以下函数来修改各章节的剧情：

```cpp
void StoryMode::setupChapter1Data()  // 第1关剧情
void StoryMode::setupChapter2Data()  // 第2关剧情
void StoryMode::setupChapter3Data()  // 第3关剧情
void StoryMode::setupChapter4Data()  // 第4关剧情
void StoryMode::setupChapter5Data()  // 第5关剧情
```

每个函数包含三个数组：
- `characterNames` - 角色名称列表
- `storyTexts` - 剧情文本列表
- `backgroundImages` - 背景图片路径列表

### 2. 修改背景图片

在 `storymode.ui` 文件中修改背景图片：
```xml
<property name="styleSheet">
 <string notr="true">QLabel { 
   background-image: url(:/images/images/your_image.jpg);
   ...
 }</string>
</property>
```

### 3. 修改拼图跳转

在 `challengemode.cpp` 的 `onChapterCompleted` 函数中修改剧情完成后的跳转逻辑：

```cpp
void ChallengeMode::onChapterCompleted(int chapterNumber)
{
    switch (chapterNumber) {
        case 1:
            // 第1关完成后的跳转
            break;
        case 2:
            // 第2关完成后的跳转
            break;
        // ... 其他章节
    }
}
```

## 功能特性

### 动画效果
- 文本淡入动画（800ms）
- 文本淡出动画（500ms）
- 平滑的透明度过渡

### 交互方式
- 鼠标左键点击切换下一句
- 动画播放期间忽略点击
- 剧情完成后自动关闭

### UI设计
- 全屏无边框窗口
- 半透明对话框背景
- 角色名称高亮显示
- 点击提示文字

## 自定义指南

### 添加新章节
1. 在 `setupChapterData()` 中添加新的 case
2. 创建对应的 `setupChapterXData()` 函数
3. 在 `challengemode.cpp` 中添加对应的按钮连接

### 修改UI样式
在 `storymode.ui` 中修改以下样式：
- 对话框背景：`dialogWidget` 的 `styleSheet`
- 文本颜色：`dialogTextLabel` 的 `styleSheet`
- 角色名称：`characterNameLabel` 的 `styleSheet`
- 背景图片：`backgroundLabel` 的 `styleSheet`

### 修改动画参数
在 `setupAnimations()` 函数中调整：
- 淡入时间：`fadeInAnimation->setDuration(800)`
- 淡出时间：`fadeOutAnimation->setDuration(500)`
- 动画曲线：`setEasingCurve(QEasingCurve::InOutQuad)`

## 注意事项

1. 确保图片路径正确，图片文件存在于项目中
2. 剧情文本数组和角色名称数组长度应该匹配
3. 背景图片路径使用Qt资源系统格式：`://images/images/filename.jpg`
4. 修改后需要重新编译项目

## 调试信息

系统会输出以下调试信息：
- 章节完成信息
- 图片加载状态
- 动画播放状态

可以通过Qt的调试输出查看这些信息。
