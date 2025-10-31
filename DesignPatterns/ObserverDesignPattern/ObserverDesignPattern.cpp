#include<bits/stdc++.h>

using namespace std;

/*
Defines a one-to-many relationship between observable and observers so that when
observable changes state, observers are notified and updated accordingly.
*/


// Abstract Observer interface : subscribers must implement update()
class ISubscriber {
public:
    virtual void update() = 0;
    virtual ~ISubscriber() {} // virtual destructor for interface
};


// Abstract Observable interface : a YouTube channel interface
class IChannel {
public:
    virtual void subscribe(ISubscriber* subscriber) = 0;
    virtual void unsubscribe(ISubscriber* subscriber) = 0;
    virtual void notifySubscribers() = 0;
    virtual ~IChannel() {}
};


// Concrete Subject : a YouTube channel that observers can subscribe to
class Channel : public IChannel {
    vector<ISubscriber*> subscribers;   // list of subscribers
    string name;
    string latestVideo;
public:
    Channel(const string& name) {
        this->name = name;
    }

    // Add a subscriber (avoid duplicates)
    void subscribe(ISubscriber* subscriber) override {
        auto it = find(subscribers.begin(), subscribers.end(), subscriber);
        if (it == subscribers.end())
            subscribers.push_back(subscriber);
    }

    // Remove a subscriber if present
    void unsubscribe(ISubscriber* subscriber) override {
        auto it = find(subscribers.begin(), subscribers.end(), subscriber);
        if (it != subscribers.end())
            subscribers.erase(it);
    }

    // Notify all subscribers about latest video
    void notifySubscribers() override {
        for (ISubscriber* subscriber : subscribers) {
            subscriber->update();
        }
    }

    // Upload a new video and notify all subscribers
    void uploadVideo(const string& title) {
        latestVideo = title;
        cout << "\n[" << name << " uploaded \"" << title << "\"]\n";
        notifySubscribers();
    }

    // Read video data
    string getVideoData() {
        return "\nCheckout our new video : " + latestVideo + "\n";
    }
};


// Concrete Observer : a subscriber to the channel
class Subscriber : public ISubscriber {
private:
    string name;
    Channel* channel;
public:
    Subscriber(const string& name, Channel *channel) {
        this->name = name;
        this->channel = channel;
    }

    // Called by Channel : prints notification message
    void update() override {
        cout << "Hey " << name << ", " << this->channel->getVideoData();
    }
};


int main() {
    // Create a channel and subscribers
    Channel *channel = new Channel("PewDiePie");

    Subscriber *subs1 = new Subscriber("Varun", channel);
    Subscriber *subs2 = new Subscriber("Tarun", channel);

    // Varun and Tarun subscriber to PewDiePie
    channel->subscribe(subs1);
    channel->subscribe(subs2);

    // Upload a video : both Varun and Tarun are notified
    channel->uploadVideo("How do walk backwards efficiently");

    // Varun unsubscribes, Tarun remains subscribed
    channel->unsubscribe(subs1);

    // Upload another video, only Tarun is notified
    channel->uploadVideo("How to touch your nose with your tongue");

    delete channel, subs1, subs2;
    return 0;
}