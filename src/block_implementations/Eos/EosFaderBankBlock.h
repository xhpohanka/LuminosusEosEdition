#ifndef EOSFADERBANKBLOCK_H
#define EOSFADERBANKBLOCK_H

#include <QElapsedTimer>
#include "core/block_data/BlockBase.h"
#include "eos_specific/EosOSCMessage.h"
#include "core/block_data/OneOutputBlock.h"
#include "utils.h"


class EosFaderBankBlock: public OneOutputBlock
{
    Q_OBJECT

    Q_PROPERTY(int page READ getPage WRITE setPageFromGui NOTIFY pageChanged)
    Q_PROPERTY(QString bankLabel READ getBankLabel NOTIFY bankLabelChanged)
    Q_PROPERTY(QList<QString> faderLabels READ getFaderLabels NOTIFY faderLabelsChanged)
    Q_PROPERTY(QList<qreal> faderLevels READ getFaderLevels NOTIFY faderLevelsChanged)
    Q_PROPERTY(QList<bool> faderSync READ getFaderSync NOTIFY faderSyncChanged)

public:

    static BlockInfo info() {
        static BlockInfo info;
        info.typeName = "Eos Fader Bank";
        info.nameInUi = "Fader Bank";
        info.category << "ETC Consoles" << "Eos";
        info.helpText = "A bank of N faders. N can be set in block settings\n\n"
                        "'Catch external faders' option will prevent jumping "
                        "when value gets not synchronized with fader (e.g. on page change)\n\n"
                        "'Feedback enabled' option controls midi feedback for faders\n\n"
                        "'Page button' in lower right corner can be mapped to any midi button. "
                        "Holding the button down and pressing fader stop button jumps to page "
                        "equal to fader index. With 10 faders you have quick access to 10 pages.\n\n"
                        "Output node can be used to signal current page to another block.\n\n"
                        "This block uses Eos OSC user 1.";
        info.qmlFile = "qrc:/qml/Blocks/Eos/EosFaderBankBlock.qml";
        info.complete<EosFaderBankBlock>();
        return info;
    }

    explicit EosFaderBankBlock(MainController* controller, QString uid);

    virtual void getAdditionalState(QJsonObject& state) const override;
    virtual void setAdditionalState(const QJsonObject& state) override;

    // block needs to be rendered for MIDI mapping to work
    virtual bool renderIfNotVisible() const override { return true; }

signals:
    void pageChanged();
    void bankLabelChanged();
    void faderLabelsChanged();
    void faderLevelsChanged();
    void faderSyncChanged();

public slots:
    virtual BlockInfo getBlockInfo() const override { return info(); }

    int getPage() const { return m_page; }
    void setPageFromGui(int value);

    QString getBankLabel() const { return m_bankLabel; }
    void setBankLabel(QString value) { m_bankLabel = value; emit bankLabelChanged(); }

    QList<QString> getFaderLabels() const { return m_faderLabels.toList(); }
    void setFaderLabelFromOsc(int faderIndex, QString label);

    QList<qreal> getFaderLevels() const { return m_faderLevels.toList(); }
    QList<bool> getFaderSync() const { return m_faderSync.toList(); }

    void setFaderLevel(int faderIndex, qreal value);
    void setFaderLevelFromGui(int faderIndex, qreal value);
    void setFaderLevelFromExt(int faderIndex, qreal value);
    void setFaderLevelFromOsc(int faderIndex, qreal value);

    void sendLoadEvent(int faderIndex, bool value);
    void sendUnloadEvent(int faderIndex);
    void sendStopEvent(int faderIndex, bool value);
    void sendFireEvent(int faderIndex, bool value);
    void sendBlEvent(bool value);

    void sendPageMinusEvent();
    void sendPagePlusEvent();

    void updateFaderCount();
    void setMasterPair();

protected slots:
    void onEosConnectionEstablished();
    void sendConfigMessage();
    void onIncomingEosMessage(const EosOSCMessage& msg);
    void onConnectionReset();
    void onMidiConnected();

private:
    int getMaxFaderPage();

protected:
    QString m_bankIndex;

    int m_page;
    int m_eosVersion;
    QString m_bankLabel;

    IntegerAttribute m_numFaders;

    QVector<QString> m_faderLabels;
    QVector<qreal> m_faderLevels;
    QVector<qreal> m_externalLevels;
    QVector<bool> m_externalLevelsValid; // we have no info about midi fader position at app start
    QVector<bool> m_faderSync;
    QVector<bool> m_feedbackInvalid;

    BoolAttribute m_catchFaders;
    QVector<QElapsedTimer> m_lastExtTime;
    QVector<QElapsedTimer> m_lastOscTime;
    BoolAttribute m_feedbackEnabled;
    BoolAttribute m_masterPair;
    bool m_wasMaster = false;

    const double m_catchThresh;
};

#endif // EOSFADERBANKBLOCK_H
