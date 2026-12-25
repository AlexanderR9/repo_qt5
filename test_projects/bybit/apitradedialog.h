#ifndef APITRADEDIALOG_H
#define APITRADEDIALOG_H

#include "lsimpledialog.h"


//Orepation Type
enum TradeOrepationType {totBuyLimit = 771, totSellLimit, totTakeProfit, totStopLoss, totBuyByMarket, totSellByMarket,
                         totCancel, totModify, totClosePosByMarket, totPosStopPrice, totNone = 0};

//TradeOperationData
struct TradeOperationData
{
    TradeOperationData() :order_type(totNone) {reset();}
    TradeOperationData(int t) :order_type(t) {reset();}

    int order_type;
    float lot_size;
    float asset_price; // cur price of ETH
    float award;    // market award of OPTION
    float strike;
    QString ticker;
    QString type; // CALL / PUT
    quint32 expirate;
    QString custom_id;
    float result; // текущий результат по открытой позе

    void reset() {lot_size = award = 0; asset_price = strike = -1;  expirate = 0; result = 0;}

    bool invalidType() const {return (order_type < totBuyLimit);}
    bool invalid() const {return (invalidType() || lot_size < 0.1 || asset_price<=0 || strike <= 0 || ticker.trimmed().isEmpty());}
    QString toStr() const {return QString("TradeOperationData: order_type=%1, lots=%2, asset_price=%3, award=%4").arg(order_type).arg(lot_size).arg(asset_price).arg(award);}

    bool isCall() const {return (type.trimmed().toLower() == "call");}
    bool downKind() const {return (order_type == totBuyLimit || order_type == totStopLoss);}
    bool upKind() const {return (order_type == totSellLimit || order_type == totTakeProfit);}
    bool redKind() const {return (order_type == totSellLimit || order_type == totStopLoss);}
    bool isBuy() const {return (order_type == totBuyLimit || order_type == totBuyByMarket);}
    bool isSell() const {return (order_type == totSellLimit || order_type == totSellByMarket);}
    bool isMarketType() const {return (order_type == totBuyByMarket || order_type == totSellByMarket);}
    bool isLimitType() const {return (order_type == totBuyLimit || order_type == totSellLimit);}

    QString strOrderType() const;

};

//APITradeDialog
class APITradeDialog : public LSimpleDialog
{
    Q_OBJECT
public:
    APITradeDialog(TradeOperationData&, QWidget*);
    virtual ~APITradeDialog() {}

    static QString captionByOrderType(int);
    static QString iconByOrderType(int);

protected:
    TradeOperationData&     m_data;

    void init();
    void updateTitle();
    void updateWidgetsSizePolicy();
    void updateKindWidget();
    void updateToStrikeWidget();

    virtual quint8 precision() const; // {return 2;}
    virtual void fillLots();

    QString genCustomId() const;

protected slots:
    virtual void slotRecalcAwardByDeviation();
    virtual void slotApply();

};


//APILinearTradeDialog
class APILinearTradeDialog : public APITradeDialog
{
    Q_OBJECT
public:
    APILinearTradeDialog(TradeOperationData&, QWidget*);
    virtual ~APILinearTradeDialog() {}

protected:
    virtual void reinitWidgeys();
    void fillLots();

    bool isByMarketType() const;
    //virtual quint8 precision() const;

protected slots:
    virtual void slotRecalcAwardByDeviation();
    virtual void slotApply();

};


//APILinearCancelDialog
class APILinearCancelDialog : public APILinearTradeDialog
{
    Q_OBJECT
public:
    APILinearCancelDialog(TradeOperationData&, QWidget*);
    virtual ~APILinearCancelDialog() {}

protected:
    virtual void reinitWidgeys();

protected slots:
    virtual void slotRecalcAwardByDeviation();
    virtual void slotApply();

};



//APILinearModifyDialog
class APILinearModifyDialog : public APILinearCancelDialog
{
    Q_OBJECT
public:
    APILinearModifyDialog(TradeOperationData&, QWidget*);
    virtual ~APILinearModifyDialog() {}

protected:
    virtual void reinitWidgeys();

protected slots:
    virtual void slotApply();

};



//////////// FOR POSITIONS CONTROL /////////////

//APIPositionControlDialog
class APIPositionControlDialog : public APITradeDialog
{
    Q_OBJECT
public:
    APIPositionControlDialog(TradeOperationData&, QWidget*);
    virtual ~APIPositionControlDialog() {}

protected:
    virtual void reinitWidgeys();

protected slots:
    virtual void slotApply();

};



#endif // APITRADEDIALOG_H


