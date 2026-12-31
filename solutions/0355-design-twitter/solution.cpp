#include <cstddef>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Twitter {
private:
    struct Tweet {
        int time;
        int id;
    };

    struct FeedCursor {
        int time;
        int user_id;
        std::size_t tweet_index;

        auto operator<(const FeedCursor& other) const -> bool {
            return time < other.time;
        }
    };

    static constexpr std::size_t feed_limit = 10;

public:
    Twitter() = default;

    auto postTweet(int userId, int tweetId) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        ++current_time_;
        tweets_[userId].push_back(Tweet{.time = current_time_, .id = tweetId});
    }

    auto getNewsFeed(int userId) -> std::vector<int> {
        std::priority_queue<FeedCursor> heap;
        auto add_candidate = [this, &heap](const int candidate_id) -> void {
            const auto found = tweets_.find(candidate_id);
            if (found == tweets_.end() || found->second.empty()) {
                return;
            }

            const auto& user_tweets = found->second;
            const std::size_t last_index = user_tweets.size() - 1;
            heap.push(FeedCursor{.time = user_tweets[last_index].time, .user_id = candidate_id, .tweet_index = last_index});
        };

        add_candidate(userId);
        const auto following = following_.find(userId);
        if (following != following_.end()) {
            for (const int followee_id : following->second) {
                add_candidate(followee_id);
            }
        }

        std::vector<int> feed;
        feed.reserve(feed_limit);
        while (!heap.empty() && feed.size() < feed_limit) {
            const FeedCursor cursor = heap.top();
            heap.pop();
            const auto& user_tweets = tweets_.at(cursor.user_id);
            feed.push_back(user_tweets[cursor.tweet_index].id);
            if (cursor.tweet_index > 0) {
                const std::size_t previous_index = cursor.tweet_index - 1;
                heap.push(FeedCursor{.time = user_tweets[previous_index].time, .user_id = cursor.user_id, .tweet_index = previous_index});
            }
        }

        return feed;
    }

    auto follow(int followerId, int followeeId) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        if (followerId != followeeId) {
            following_[followerId].insert(followeeId);
        }
    }

    auto unfollow(int followerId, int followeeId) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        following_[followerId].erase(followeeId);
    }

private:
    int current_time_ = 0;
    std::unordered_map<int, std::vector<Tweet>> tweets_;
    std::unordered_map<int, std::unordered_set<int>> following_;
};
