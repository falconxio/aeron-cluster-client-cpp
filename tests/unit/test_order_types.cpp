#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <string>

#include <aeron_cluster/order_types.hpp>

using namespace aeron_cluster;

class OrderTypesTest : public ::testing::Test {
protected:
    Order create_valid_order() {
        Order order("ETH", "USDC", "BUY", 1.5, "LIMIT", "test-client");
        order.id = "test-order-123";
        order.limit_price = 3500.0;
        order.time_in_force = "GTC";
        return order;
    }
};

TEST_F(OrderTypesTest, ValidOrderPassesValidation) {
    const auto order = create_valid_order();

    EXPECT_TRUE(order.is_valid());
    EXPECT_TRUE(order.validate().empty());
}

TEST_F(OrderTypesTest, InvalidOrderFailsValidation) {
    auto order = create_valid_order();
    order.id.clear();

    const auto errors = order.validate();
    EXPECT_FALSE(order.is_valid());
    EXPECT_FALSE(errors.empty());
    EXPECT_EQ(errors.front(), "Order ID is required");
}

TEST_F(OrderTypesTest, NonFiniteNumbersFailValidation) {
    auto order = create_valid_order();
    order.quantity = std::numeric_limits<double>::quiet_NaN();
    EXPECT_FALSE(order.is_valid());

    order = create_valid_order();
    order.limit_price = std::numeric_limits<double>::infinity();
    EXPECT_FALSE(order.is_valid());
}

TEST_F(OrderTypesTest, FactoryCreatesValidOrders) {
    const auto market_order = OrderFactory::create_market_buy("BTC", "USD", 0.1, 12345);
    ASSERT_NE(market_order, nullptr);
    EXPECT_TRUE(market_order->is_valid());
    EXPECT_EQ(market_order->order_type, "MARKET");
    EXPECT_EQ(market_order->side, "BUY");
    EXPECT_EQ(market_order->time_in_force, "IOC");

    const auto limit_order = OrderFactory::create_limit_sell("ETH", "USDC", 2.0, 3400.0, 12345);
    ASSERT_NE(limit_order, nullptr);
    EXPECT_TRUE(limit_order->is_valid());
    EXPECT_EQ(limit_order->order_type, "LIMIT");
    EXPECT_EQ(limit_order->side, "SELL");
    EXPECT_DOUBLE_EQ(limit_order->limit_price, 3400.0);
}

TEST_F(OrderTypesTest, JsonSerializationPreservesOrderTypeAndPrice) {
    const auto order = create_valid_order();
    const std::string json = order.to_json();

    EXPECT_FALSE(json.empty());
    EXPECT_NE(json.find("\"order_type\":\"limit\""), std::string::npos);
    EXPECT_NE(json.find("\"limit_price\":3500"), std::string::npos);
    EXPECT_EQ(json.find("Bearer"), std::string::npos);
}

TEST_F(OrderTypesTest, PortfolioRejectsUnaffordableAndUnknownMarketBuys) {
    Portfolio portfolio;
    portfolio.update_balance(Balance{"USDC", 3500.0, 3500.0, 0.0, 3500.0, 0});

    const auto affordable = OrderFactory::create_limit_buy("ETH", "USDC", 1.0, 3500.0);
    const auto unaffordable = OrderFactory::create_limit_buy("ETH", "USDC", 1.0, 3500.01);
    const auto market_buy = OrderFactory::create_market_buy("ETH", "USDC", 1.0);

    EXPECT_TRUE(portfolio.can_place_order(*affordable));
    EXPECT_FALSE(portfolio.can_place_order(*unaffordable));
    EXPECT_FALSE(portfolio.can_place_order(*market_buy));
}
