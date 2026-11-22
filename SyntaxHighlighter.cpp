#include "SyntaxHighlighter.h"

SyntaxHighlighter::SyntaxHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    setupRules();
}

void SyntaxHighlighter::setLanguage(ProgrammingLanguage lang) {
    m_lang = lang;
    setupRules();
    rehighlight();
}

void SyntaxHighlighter::setupRules() {
    highlightingRules.clear();
    HighlightingRule rule;

    QStringList keywordPatterns;

    switch (m_lang) {
    case ProgrammingLanguage::Cpp:
        keywordPatterns = {
            "\\bchar\\b", "\\bclass\\b", "\\bconst\\b", "\\bdouble\\b",
            "\\benum\\b", "\\bexplicit\\b", "\\bfriend\\b", "\\binline\\b",
            "\\bint\\b", "\\blong\\b", "\\bnamespace\\b", "\\boperator\\b",
            "\\bprivate\\b", "\\bprotected\\b", "\\bpublic\\b", "\\bshort\\b",
            "\\bsignals\\b", "\\bsigned\\b", "\\bslots\\b", "\\bstatic\\b",
            "\\bstruct\\b", "\\btemplate\\b", "\\btypedef\\b", "\\btypename\\b",
            "\\bunion\\b", "\\bunsigned\\b", "\\bvirtual\\b", "\\bvoid\\b",
            "\\bvolatile\\b", "\\bbool\\b", "\\bif\\b", "\\belse\\b", "\\bfor\\b",
            "\\bwhile\\b", "\\breturn\\b", "\\binclude\\b"
        };
        break;
    case ProgrammingLanguage::Python:
        keywordPatterns = {
            "\\band\\b", "\\bas\\b", "\\bassert\\b", "\\bbreak\\b", "\\bclass\\b",
            "\\bcontinue\\b", "\\bdef\\b", "\\bdel\\b", "\\belif\\b", "\\belse\\b",
            "\\bexcept\\b", "\\bFalse\\b", "\\bfinally\\b", "\\bfor\\b", "\\bfrom\\b",
            "\\bglobal\\b", "\\bif\\b", "\\bimport\\b", "\\bin\\b", "\\bis\\b",
            "\\blambda\\b", "\\bNone\\b", "\\bnonlocal\\b", "\\bnot\\b", "\\bor\\b",
            "\\bpass\\b", "\\braise\\b", "\\breturn\\b", "\\bTrue\\b", "\\btry\\b",
            "\\bwhile\\b", "\\bwith\\b", "\\byield\\b"
        };
        break;
    case ProgrammingLanguage::Go:
        keywordPatterns = {
            "\\bbreak\\b", "\\bcase\\b", "\\bchan\\b", "\\bconst\\b", "\\bcontinue\\b",
            "\\bdefault\\b", "\\bdefer\\b", "\\belse\\b", "\\bfallthrough\\b",
            "\\bfor\\b", "\\bfunc\\b", "\\bgo\\b", "\\bgoto\\b", "\\bif\\b",
            "\\bimport\\b", "\\binterface\\b", "\\bmap\\b", "\\bpackage\\b", "\\brange\\b",
            "\\breturn\\b", "\\bselect\\b", "\\bstruct\\b", "\\bswitch\\b", "\\btype\\b",
            "\\bvar\\b"
        };
        break;
    case ProgrammingLanguage::JavaScript:
        keywordPatterns = {
            "\\basync\\b", "\\bawait\\b", "\\bbreak\\b", "\\bcase\\b", "\\bcatch\\b",
            "\\bclass\\b", "\\bconst\\b", "\\bcontinue\\b", "\\bdebugger\\b", "\\bdefault\\b",
            "\\bdelete\\b", "\\bdo\\b", "\\belse\\b", "\\benum\\b", "\\bexport\\b",
            "\\bextends\\b", "\\bfalse\\b", "\\bfinally\\b", "\\bfor\\b", "\\bfunction\\b",
            "\\bif\\b", "\\bimport\\b", "\\bin\\b", "\\binstanceof\\b", "\\bnew\\b",
            "\\bnull\\b", "\\breturn\\b", "\\bsuper\\b", "\\bswitch\\b", "\\bthis\\b",
            "\\bthrow\\b", "\\btrue\\b", "\\btry\\b", "\\btypeof\\b", "\\bvar\\b",
            "\\bvoid\\b", "\\bwhile\\b", "\\bwith\\b", "\\byield\\b", "\\blet\\b"
        };
        break;
    case ProgrammingLanguage::Java:
        keywordPatterns = {
            "\\babstract\\b", "\\bassert\\b", "\\bboolean\\b", "\\bbreak\\b", "\\bbyte\\b",
            "\\bcase\\b", "\\bcatch\\b", "\\bchar\\b", "\\bclass\\b", "\\bconst\\b",
            "\\bcontinue\\b", "\\bdefault\\b", "\\bdo\\b", "\\bdouble\\b", "\\belse\\b",
            "\\benum\\b", "\\bextends\\b", "\\bfinal\\b", "\\bfinally\\b", "\\bfloat\\b",
            "\\bfor\\b", "\\bgoto\\b", "\\bif\\b", "\\bimplements\\b", "\\bimport\\b",
            "\\binstanceof\\b", "\\bint\\b", "\\binterface\\b", "\\blong\\b", "\\bnative\\b",
            "\\bnew\\b", "\\bpackage\\b", "\\bprivate\\b", "\\bprotected\\b", "\\bpublic\\b",
            "\\breturn\\b", "\\bshort\\b", "\\bstatic\\b", "\\bsuper\\b", "\\bswitch\\b",
            "\\bthis\\b", "\\bthrow\\b", "\\bthrows\\b", "\\btry\\b", "\\bvoid\\b",
            "\\bvolatile\\b", "\\bwhile\\b", "\\btrue\\b", "\\bfalse\\b", "\\bnull\\b"
        };
        break;
    case ProgrammingLanguage::Bash:
        keywordPatterns = {
            "\\bif\\b", "\\bthen\\b", "\\belse\\b", "\\belif\\b",
            "\\bfi\\b", "\\bcase\\b", "\\besac\\b", "\\bfor\\b", "\\bselect\\b",
            "\\bwhile\\b", "\\buntil\\b", "\\bdo\\b", "\\bdone\\b", "\\bin\\b",
            "\\bfunction\\b", "\\btime\\b", "\\breturn\\b", "\\bexit\\b", "\\blocal\\b",
            "\\bdeclare\\b"
        };
        break;
    case ProgrammingLanguage::Rust:
        keywordPatterns = {
            // Mots-clés
            "\\bas\\b", "\\basync\\b", "\\bawait\\b", "\\bbreak\\b", "\\bconst\\b",
            "\\bcontinue\\b", "\\bcrate\\b", "\\bdyn\\b", "\\belse\\b", "\\benum\\b",
            "\\bextern\\b", "\\bfalse\\b", "\\bfn\\b", "\\bfor\\b", "\\bif\\b",
            "\\bimpl\\b", "\\bin\\b", "\\blet\\b", "\\bloop\\b", "\\bmatch\\b",
            "\\bmod\\b", "\\bmove\\b", "\\bmut\\b", "\\bpub\\b", "\\bref\\b",
            "\\breturn\\b", "\\bself\\b", "\\bSelf\\b", "\\bstatic\\b", "\\bstruct\\b",
            "\\bsuper\\b", "\\btrait\\b", "\\btrue\\b", "\\btype\\b", "\\bunsafe\\b",
            "\\buse\\b", "\\bwhere\\b", "\\bwhile\\b",
            // Types primitifs
            "\\bi8\\b", "\\bi16\\b", "\\bi32\\b", "\\bi64\\b", "\\bi128\\b", "\\bisize\\b",
            "\\bu8\\b", "\\bu16\\b", "\\bu32\\b", "\\bu64\\b", "\\bu128\\b", "\\busize\\b",
            "\\bf32\\b", "\\bf64\\b", "\\bbool\\b", "\\bchar\\b", "\\bstr\\b"
        };
        break;
    case ProgrammingLanguage::Html:
    case ProgrammingLanguage::Xml:
        // For HTML/XML, keywords are handled as markup tags
        break;
    }

    for (const QString &pattern : keywordPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    // Special Rules for HTML / XML Tags and Comments
    if (m_lang == ProgrammingLanguage::Html || m_lang == ProgrammingLanguage::Xml) {
        // Opening/closing tag start + name (e.g. <div, </span, <br)
        rule.pattern = QRegularExpression("</?[a-zA-Z0-9_-]+");
        rule.format = tagFormat;
        highlightingRules.append(rule);

        // Tag closing brackets (e.g. > or />)
        rule.pattern = QRegularExpression("/?>");
        rule.format = tagFormat;
        highlightingRules.append(rule);

        // Comments (<!-- ... -->)
        rule.pattern = QRegularExpression("<!--[^>]*-->");
        rule.format = singleLineCommentFormat;
        highlightingRules.append(rule);
    } else {
        if (m_lang == ProgrammingLanguage::Rust) {
            // Macros : println!, vec!, format!...
            rule.pattern = QRegularExpression("\\b[A-Za-z_][A-Za-z0-9_]*(?=!)");
            rule.format = functionFormat;
            highlightingRules.append(rule);

            // Attributs : #[derive(Debug)], #![allow(...)]
            rule.pattern = QRegularExpression("#!?\\[[^\\]]*\\]");
            rule.format = tagFormat;
            highlightingRules.append(rule);

            // Lifetimes : 'a, 'static (sans confondre avec les char comme 'a')
            rule.pattern = QRegularExpression("'[A-Za-z_][A-Za-z0-9_]*(?!['A-Za-z0-9_])");
            rule.format = tagFormat;
            highlightingRules.append(rule);
        }
        // Standard Line Comments
        if (m_lang == ProgrammingLanguage::Python) {
            rule.pattern = QRegularExpression("#[^\n]*");
        } else {
            rule.pattern = QRegularExpression("//[^\n]*");
        }
        if (m_lang == ProgrammingLanguage::Bash) {
            rule.pattern = QRegularExpression("#[^\n]*");
        }
        rule.format = singleLineCommentFormat;
        highlightingRules.append(rule);
    }

    // Quotations / Strings
    rule.pattern = QRegularExpression("\".*?\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    // Functions (skip for HTML/XML)
    if (m_lang != ProgrammingLanguage::Html && m_lang != ProgrammingLanguage::Xml) {
        rule.pattern = QRegularExpression("\\b[A-Za-z0-9_]+(?=\\()");
        rule.format = functionFormat;
        highlightingRules.append(rule);
    }
}

void SyntaxHighlighter::setTheme(EditorTheme theme) {
    m_theme = theme;
    keywordFormat.setFontWeight(QFont::Bold);
    tagFormat.setFontWeight(QFont::Bold);

    switch (theme) {
    case EditorTheme::Light:
        keywordFormat.setForeground(Qt::darkBlue);
        singleLineCommentFormat.setForeground(Qt::darkGreen);
        quotationFormat.setForeground(Qt::darkRed);
        functionFormat.setForeground(Qt::blue);
        tagFormat.setForeground(Qt::darkMagenta);
        break;
    case EditorTheme::DarkVS:
        keywordFormat.setForeground(QColor(86, 156, 214));
        singleLineCommentFormat.setForeground(QColor(106, 153, 85));
        quotationFormat.setForeground(QColor(214, 157, 133));
        functionFormat.setForeground(QColor(220, 220, 170));
        tagFormat.setForeground(QColor(78, 201, 176));
        break;
    case EditorTheme::Monokai:
        keywordFormat.setForeground(QColor(249, 38, 114));
        singleLineCommentFormat.setForeground(QColor(117, 113, 94));
        quotationFormat.setForeground(QColor(230, 219, 116));
        functionFormat.setForeground(QColor(166, 226, 46));
        tagFormat.setForeground(QColor(102, 217, 239));
        break;
    case EditorTheme::SolarizedDark:
        keywordFormat.setForeground(QColor(38, 139, 210));
        singleLineCommentFormat.setForeground(QColor(133, 153, 0));
        quotationFormat.setForeground(QColor(42, 161, 152));
        functionFormat.setForeground(QColor(181, 137, 0));
        tagFormat.setForeground(QColor(203, 75, 22));
        break;
    case EditorTheme::Nord:
        keywordFormat.setForeground(QColor(129, 161, 193));
        singleLineCommentFormat.setForeground(QColor(97, 110, 136));
        quotationFormat.setForeground(QColor(163, 190, 140));
        functionFormat.setForeground(QColor(136, 192, 208));
        tagFormat.setForeground(QColor(180, 142, 173));
        break;
    case EditorTheme::Dracula:
        keywordFormat.setForeground(QColor(255, 121, 198)); // Pink
        singleLineCommentFormat.setForeground(QColor(98, 114, 164)); // Muted Blue-Gray
        quotationFormat.setForeground(QColor(241, 250, 140)); // Yellow
        functionFormat.setForeground(QColor(80, 250, 123)); // Green
        tagFormat.setForeground(QColor(139, 233, 253)); // Cyan
        break;
    case EditorTheme::OneDark:
        keywordFormat.setForeground(QColor(198, 120, 221)); // Purple
        singleLineCommentFormat.setForeground(QColor(92, 99, 112)); // Gray
        quotationFormat.setForeground(QColor(152, 195, 121)); // Green
        functionFormat.setForeground(QColor(97, 175, 239)); // Blue
        tagFormat.setForeground(QColor(224, 108, 117)); // Red/Coral
        break;
    case EditorTheme::GitHubDark:
        keywordFormat.setForeground(QColor(255, 123, 114)); // Salmon/Red
        singleLineCommentFormat.setForeground(QColor(139, 148, 158)); // Gray
        quotationFormat.setForeground(QColor(165, 214, 255)); // Light Blue
        functionFormat.setForeground(QColor(210, 168, 255)); // Purple
        tagFormat.setForeground(QColor(119, 221, 169)); // Mint Green
        break;
    case EditorTheme::Coffee:
        keywordFormat.setForeground(QColor(165, 82, 45));       // Terracotta / Rust
        singleLineCommentFormat.setForeground(QColor(115, 125, 95)); // Warm Olive Gray
        quotationFormat.setForeground(QColor(140, 95, 20));     // Deep Amber / Bronze
        functionFormat.setForeground(QColor(41, 105, 138));     // Deep Slate Blue
        tagFormat.setForeground(QColor(115, 66, 128));          // Warm Plum
        break;
    }
    setupRules();
    rehighlight();
}

void SyntaxHighlighter::highlightBlock(const QString &text) {
    for (const HighlightingRule &rule : std::as_const(highlightingRules)) {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }    
}