#include "deepfw/redis/detail/reply_data.hpp"

#include <cstring>
#include <cstdlib>

extern "C" {


/* https://github.com/redis/hiredis/issues/313#issuecomment-215331937 */
DEEPFW_REDISLIBRARY_PRIVATE redisReply * dupReplyObject(redisReply * other)
{
    redisReply* r = (redisReply*) calloc(1, sizeof(*r));
    memcpy(r, other, sizeof(*r));

    // copy str
    if(REDIS_REPLY_ERROR == other->type ||
       REDIS_REPLY_STRING == other->type ||
       REDIS_REPLY_STATUS == other->type)
    {
        r->str = (char*) malloc(other->len+1);
        memcpy(r->str, other->str, other->len);
        r->str[other->len] = '\0';

    } else if(REDIS_REPLY_ARRAY == other->type) { //copy array

        r->element = (redisReply**) calloc(other->elements, sizeof(redisReply*));
        memset(r->element, 0, r->elements * sizeof(redisReply*));
        for(uint32_t x = 0; x < other->elements; ++x) {
            if(nullptr != other->element[x]) {

                if(nullptr == (r->element[x] = dupReplyObject(other->element[x]))) {
                    freeReplyObject(r);
                    return nullptr;
                }
            }
        }
    }

    return r;
}

}

deepfw::redis::detail::reply_pointer::reply_pointer(redisReply *&&p) {
    this->ptr_ = p;
    p = nullptr;
}

deepfw::redis::detail::reply_pointer::reply_pointer(const deepfw::redis::detail::reply_pointer &other)
    : ptr_{dupReplyObject(other.ptr_)}
{}

deepfw::redis::detail::reply_pointer::reply_pointer(deepfw::redis::detail::reply_pointer &&other) {
    this->ptr_ = other.ptr_;
    other.ptr_ = nullptr;
}

deepfw::redis::detail::reply_pointer::~reply_pointer() {
    if(this->ptr_ != nullptr)
        freeReplyObject(this->ptr_);
}

redisReply * deepfw::redis::detail::reply_pointer::operator->() const {
    return this->ptr_;
}

deepfw::redis::detail::reply_pointer::operator redisReply * () {
    return this->ptr_;
}

bool deepfw::redis::detail::reply_pointer::operator==(redisReply * other) const
{
    return this->ptr_ == other;
}

deepfw::redis::detail::reply_data::reply_data(redisReply *&&ptr)
    : reply_{std::move(ptr)}
{
    if(this->reply_ != nullptr && this->reply_->type == REDIS_REPLY_ARRAY) {
        for(std::size_t x = 0; x < this->reply_->elements; ++x) {
            redisReply * copy = dupReplyObject(this->reply_->element[x]);
            this->elements_.push_back(deepfw::redis::detail::reply_pointer{std::move(copy)});
        }
    }

    ptr = nullptr;
}

deepfw::redis::detail::reply_data::reply_data(const reply_data &other)
    : reply_{other.reply_},
      elements_{other.elements_}
{}

deepfw::redis::detail::reply_data::reply_data(reply_data &&other)
    : reply_{std::move(other.reply_)},
      elements_{std::move(other.elements_)}
{}
