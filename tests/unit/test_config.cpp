#include <gtest/gtest.h>

#include <aeron_cluster/cluster_client.hpp>

using namespace aeron_cluster;

class ConfigTest : public ::testing::Test {};

TEST_F(ConfigTest, DefaultConfigurationIsValid) {
    ClusterClientConfig config;

    EXPECT_NO_THROW(config.validate());
    EXPECT_FALSE(config.cluster_endpoints.empty());
    EXPECT_GT(config.response_timeout.count(), 0);
    EXPECT_GE(config.max_retries, 0);
    EXPECT_FALSE(config.aeron_dir.empty());
}

TEST_F(ConfigTest, BuilderPatternWorks) {
    auto config = ClusterClientConfigBuilder()
        .with_cluster_endpoints({"localhost:9001", "localhost:9002"})
        .with_response_timeout(std::chrono::seconds(30))
        .with_max_retries(5)
        .with_client_id("test-client")
        .build();

    EXPECT_EQ(config.cluster_endpoints.size(), 2);
    EXPECT_EQ(config.response_timeout, std::chrono::seconds(30));
    EXPECT_EQ(config.max_retries, 5);
    EXPECT_EQ(config.client_id, "test-client");
}

TEST_F(ConfigTest, ValidationCatchesEmptyEndpoints) {
    EXPECT_THROW(
        ClusterClientConfigBuilder().with_cluster_endpoints({}).build(),
        std::invalid_argument);
}

TEST_F(ConfigTest, ValidationCatchesInvalidTimeout) {
    EXPECT_THROW(
        ClusterClientConfigBuilder()
            .with_response_timeout(std::chrono::milliseconds(-1))
            .build(),
        std::invalid_argument);
}

TEST_F(ConfigTest, ValidationCatchesInvalidPortRange) {
    EXPECT_THROW(
        ClusterClientConfig::find_available_port(0, 65535),
        std::invalid_argument);
    EXPECT_THROW(
        ClusterClientConfig::find_available_port(5000, 4999),
        std::invalid_argument);
    EXPECT_THROW(
        ClusterClientConfig::find_available_port(1, 65536),
        std::invalid_argument);
}
