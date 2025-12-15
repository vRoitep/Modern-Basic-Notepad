// A simple notepad app I'm working on - nothing fancy, just needs to get the job done
// Let's start with the usual Qt suspects
#include <QApplication>
#include <QMainWindow>
#include <QTextEdit>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QFontDialog>
#include <QColorDialog>
#include <QStatusBar>
#include <QLabel>
#include <QCloseEvent>
#include <QFile>
#include <QTextStream>
#include <QSettings>
// For the word count regex - probably could do this simpler but it works
#include <QRegularExpression>

// Main window class for our little text editor
class ModernNotepad : public QMainWindow {
    Q_OBJECT

private:
    QTextEdit* editorWidget;      // The main text area
    QString currentFilePath;      // Where are we saving to?
    bool hasUnsavedChanges;       // Flag for dirty state
    QLabel* statusMessage;        // Status bar message area
    QLabel* statsDisplay;         // Character/word counter

public:
    ModernNotepad(QWidget* parent = nullptr) : QMainWindow(parent), hasUnsavedChanges(false) {
        // Basic window setup
        setWindowTitle("Modern Notepad");
        setMinimumSize(800, 600); // Minimum reasonable size
        
        // Create the main text editor
        editorWidget = new QTextEdit(this);
        // Remove that ugly border - looks cleaner this way
        editorWidget->setStyleSheet("QTextEdit { border: none; padding: 10px; }");
        setCentralWidget(editorWidget);
        
        // Status bar setup - I like having feedback for the user
        setupStatusBar();
        
        // Build all the menus
        createMenuSystem();
        
        // Load any saved preferences
        restorePreferences();
        
        // Connect the text change signal - for character count and modified flag
        connect(editorWidget, &QTextEdit::textChanged, this, &ModernNotepad::handleTextChange);
        
        // Initial stats update
        updateStatistics();
    }

private slots:
    // File menu actions
    void newDocument() {
        // Check if we need to save current work first
        if (confirmSaveIfNeeded()) {
            editorWidget->clear();
            currentFilePath.clear();
            hasUnsavedChanges = false;
            updateWindowTitle();
            statusMessage->setText("New document created");
        }
    }

    void openDocument() {
        if (confirmSaveIfNeeded()) {
            QString fileToOpen = QFileDialog::getOpenFileName(this, 
                "Open Text File", "", 
                "Text Files (*.txt);;All Files (*)");
            
            if (!fileToOpen.isEmpty()) {
                loadDocumentFile(fileToOpen);
            }
        }
    }

    void saveDocument() {
        if (currentFilePath.isEmpty()) {
            saveDocumentAs();
        } else {
            writeToFile(currentFilePath);
        }
    }

    void saveDocumentAs() {
        QString saveLocation = QFileDialog::getSaveFileName(this, 
            "Save Document", "", 
            "Text Files (*.txt);;All Files (*)");
        
        if (!saveLocation.isEmpty()) {
            writeToFile(saveLocation);
        }
    }

    // Format menu actions
    void changeFont() {
        bool userAccepted;
        QFont chosenFont = QFontDialog::getFont(&userAccepted, editorWidget->font(), this);
        
        if (userAccepted) {
            editorWidget->setFont(chosenFont);
            statusMessage->setText("Font updated");
        }
    }

    void changeTextColor() {
        QColor newColor = QColorDialog::getColor(editorWidget->textColor(), this);
        
        if (newColor.isValid()) {
            editorWidget->setTextColor(newColor);
            statusMessage->setText("Text color changed");
        }
    }

    void changeBackgroundColor() {
        QColor bgColor = QColorDialog::getColor(editorWidget->palette().base().color(), this);
        
        if (bgColor.isValid()) {
            QPalette editorPalette = editorWidget->palette();
            editorPalette.setColor(QPalette::Base, bgColor);
            editorWidget->setPalette(editorPalette);
            statusMessage->setText("Background color updated");
        }
    }

    void showAboutDialog() {
        QMessageBox::about(this, "About This Notepad",
            "<h3>Modern Notepad</h3>"
            "<p>A simple text editor I put together using Qt.</p>"
            "<p>It does what you'd expect:</p>"
            "<ul>"
            "<li>Create, open, and save text files</li>"
            "<li>All the basic editing stuff (cut/copy/paste/etc)</li>"
            "<li>Change fonts and colors</li>"
            "<li>Track character and word counts</li>"
            "<li>Remembers your settings</li>"
            "</ul>"
            "<p>Nothing revolutionary, but it gets the job done.</p>");
    }

    void handleTextChange() {
        // Only update the modified flag if it wasn't already set
        if (!hasUnsavedChanges) {
            hasUnsavedChanges = true;
            updateWindowTitle();
        }
        updateStatistics();
    }

private:
    // Helper methods
    
    void setupStatusBar() {
        statusMessage = new QLabel("Ready to type", this);
        statsDisplay = new QLabel("Characters: 0 | Words: 0", this);
        
        statusBar()->addWidget(statusMessage, 1);
        statusBar()->addPermanentWidget(statsDisplay);
    }

    void createMenuSystem() {
        // File menu
        QMenu* fileMenu = menuBar()->addMenu("&File");
        
        QAction* newAction = fileMenu->addAction("&New");
        newAction->setShortcut(QKeySequence::New);
        connect(newAction, &QAction::triggered, this, &ModernNotepad::newDocument);
        
        QAction* openAction = fileMenu->addAction("&Open...");
        openAction->setShortcut(QKeySequence::Open);
        connect(openAction, &QAction::triggered, this, &ModernNotepad::openDocument);
        
        fileMenu->addSeparator();
        
        QAction* saveAction = fileMenu->addAction("&Save");
        saveAction->setShortcut(QKeySequence::Save);
        connect(saveAction, &QAction::triggered, this, &ModernNotepad::saveDocument);
        
        QAction* saveAsAction = fileMenu->addAction("Save &As...");
        saveAsAction->setShortcut(QKeySequence::SaveAs);
        connect(saveAsAction, &QAction::triggered, this, &ModernNotepad::saveDocumentAs);
        
        fileMenu->addSeparator();
        
        QAction* exitAction = fileMenu->addAction("E&xit");
        exitAction->setShortcut(QKeySequence::Quit);
        connect(exitAction, &QAction::triggered, this, &QWidget::close);
        
        // Edit menu (mostly just forwarding to QTextEdit)
        QMenu* editMenu = menuBar()->addMenu("&Edit");
        
        QAction* undoAction = editMenu->addAction("&Undo");
        undoAction->setShortcut(QKeySequence::Undo);
        connect(undoAction, &QAction::triggered, editorWidget, &QTextEdit::undo);
        
        QAction* redoAction = editMenu->addAction("&Redo");
        redoAction->setShortcut(QKeySequence::Redo);
        connect(redoAction, &QAction::triggered, editorWidget, &QTextEdit::redo);
        
        editMenu->addSeparator();
        
        QAction* cutAction = editMenu->addAction("Cu&t");
        cutAction->setShortcut(QKeySequence::Cut);
        connect(cutAction, &QAction::triggered, editorWidget, &QTextEdit::cut);
        
        QAction* copyAction = editMenu->addAction("&Copy");
        copyAction->setShortcut(QKeySequence::Copy);
        connect(copyAction, &QAction::triggered, editorWidget, &QTextEdit::copy);
        
        QAction* pasteAction = editMenu->addAction("&Paste");
        pasteAction->setShortcut(QKeySequence::Paste);
        connect(pasteAction, &QAction::triggered, editorWidget, &QTextEdit::paste);
        
        editMenu->addSeparator();
        
        QAction* selectAllAction = editMenu->addAction("Select &All");
        selectAllAction->setShortcut(QKeySequence::SelectAll);
        connect(selectAllAction, &QAction::triggered, editorWidget, &QTextEdit::selectAll);
        
        // Format menu
        QMenu* formatMenu = menuBar()->addMenu("F&ormat");
        
        QAction* fontAction = formatMenu->addAction("&Font...");
        connect(fontAction, &QAction::triggered, this, &ModernNotepad::changeFont);
        
        QAction* textColorAction = formatMenu->addAction("&Text Color...");
        connect(textColorAction, &QAction::triggered, this, &ModernNotepad::changeTextColor);
        
        QAction* bgColorAction = formatMenu->addAction("&Background Color...");
        connect(bgColorAction, &QAction::triggered, this, &ModernNotepad::changeBackgroundColor);
        
        // Help menu
        QMenu* helpMenu = menuBar()->addMenu("&Help");
        
        QAction* aboutAction = helpMenu->addAction("&About");
        connect(aboutAction, &QAction::triggered, this, &ModernNotepad::showAboutDialog);
    }

    void loadDocumentFile(const QString& filename) {
        QFile documentFile(filename);
        
        if (!documentFile.open(QFile::ReadOnly | QFile::Text)) {
            QMessageBox::warning(this, "Couldn't Open File", 
                QString("Failed to open %1:\n%2")
                    .arg(filename)
                    .arg(documentFile.errorString()));
            return;
        }

        QTextStream fileReader(&documentFile);
        editorWidget->setPlainText(fileReader.readAll());
        
        currentFilePath = filename;
        hasUnsavedChanges = false;
        updateWindowTitle();
        
        QString shortName = QFileInfo(filename).fileName();
        statusMessage->setText(QString("Loaded: %1").arg(shortName));
    }

    bool writeToFile(const QString& filename) {
        QFile outputFile(filename);
        
        if (!outputFile.open(QFile::WriteOnly | QFile::Text)) {
            QMessageBox::warning(this, "Save Failed",
                QString("Couldn't write to %1:\n%2")
                    .arg(filename)
                    .arg(outputFile.errorString()));
            return false;
        }

        QTextStream fileWriter(&outputFile);
        fileWriter << editorWidget->toPlainText();
        
        currentFilePath = filename;
        hasUnsavedChanges = false;
        updateWindowTitle();
        
        QString shortName = QFileInfo(filename).fileName();
        statusMessage->setText(QString("Saved: %1").arg(shortName));
        
        return true;
    }

    bool confirmSaveIfNeeded() {
        // If there are no changes, just continue
        if (!hasUnsavedChanges) return true;
        
        // Ask the user what they want to do
        QMessageBox::StandardButton userChoice = QMessageBox::warning(
            this, 
            "Wait - Unsaved Changes!",
            "You've made changes that haven't been saved.\nSave before continuing?",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
        );
        
        if (userChoice == QMessageBox::Save) {
            saveDocument();
            return true;
        } else if (userChoice == QMessageBox::Cancel) {
            return false; // User changed their mind
        }
        
        return true; // User chose to discard changes
    }

    void updateWindowTitle() {
        QString titleText;
        
        if (currentFilePath.isEmpty()) {
            titleText = "Untitled";
        } else {
            titleText = QFileInfo(currentFilePath).fileName();
        }
        
        // Add asterisk if we have unsaved changes
        if (hasUnsavedChanges) {
            titleText += " *";
        }
        
        setWindowTitle(titleText + " - Modern Notepad");
    }

    void updateStatistics() {
        QString content = editorWidget->toPlainText();
        int charCount = content.length();
        
        // Split by whitespace for word count
        QStringList words = content.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        int wordCount = words.count();
        
        statsDisplay->setText(
            QString("Characters: %1 | Words: %2").arg(charCount).arg(wordCount)
        );
    }

    void restorePreferences() {
        QSettings appSettings("ModernNotepad", "UserPreferences");
        
        // Restore window size and position
        restoreGeometry(appSettings.value("windowGeometry").toByteArray());
        
        // Restore font if we saved one
        QFont savedFont;
        QString fontString = appSettings.value("editorFont", editorWidget->font().toString()).toString();
        savedFont.fromString(fontString);
        editorWidget->setFont(savedFont);
    }

    void storePreferences() {
        QSettings appSettings("ModernNotepad", "UserPreferences");
        
        appSettings.setValue("windowGeometry", saveGeometry());
        appSettings.setValue("editorFont", editorWidget->font().toString());
    }

protected:
    // Handle window close event
    void closeEvent(QCloseEvent* event) override {
        if (confirmSaveIfNeeded()) {
            storePreferences(); // Save settings before quitting
            event->accept(); // Good to close
        } else {
            event->ignore(); // User canceled, don't close
        }
    }
};

// Main entry point
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // Set some basic app info
    app.setApplicationName("Modern Notepad");
    app.setOrganizationName("MyApps");
    
    ModernNotepad editorWindow;
    editorWindow.show();
    
    return app.exec();
}

// MOC stuff goes at the end
#include "ModernNotepad.moc"