// 你需要提交这份代码
#pragma once

#include "visitor.h"

struct calculator : visitor {
    std::any visit_num(num_node *ctx) override {
        return ctx->number;
    }
    
    std::any visit_add(add_node *ctx) override {
        std::any left_result = ctx->lnode->accept(this);
        std::any right_result = ctx->rnode->accept(this);
        
        // Try double first
        if (auto left_val = std::any_cast<double>(&left_result)) {
            if (auto right_val = std::any_cast<double>(&right_result)) {
                return *left_val + *right_val;
            }
        }
        
        // Try long long
        if (auto left_val = std::any_cast<long long>(&left_result)) {
            if (auto right_val = std::any_cast<long long>(&right_result)) {
                return *left_val + *right_val;
            }
        }
        
        return std::any();
    }
    
    std::any visit_sub(sub_node *ctx) override {
        std::any left_result = ctx->lnode->accept(this);
        std::any right_result = ctx->rnode->accept(this);
        
        // Try double first
        if (auto left_val = std::any_cast<double>(&left_result)) {
            if (auto right_val = std::any_cast<double>(&right_result)) {
                return *left_val - *right_val;
            }
        }
        
        // Try long long
        if (auto left_val = std::any_cast<long long>(&left_result)) {
            if (auto right_val = std::any_cast<long long>(&right_result)) {
                return *left_val - *right_val;
            }
        }
        
        return std::any();
    }
    
    std::any visit_mul(mul_node *ctx) override {
        std::any left_result = ctx->lnode->accept(this);
        std::any right_result = ctx->rnode->accept(this);
        
        // Try double first
        if (auto left_val = std::any_cast<double>(&left_result)) {
            if (auto right_val = std::any_cast<double>(&right_result)) {
                return *left_val * *right_val;
            }
        }
        
        // Try long long
        if (auto left_val = std::any_cast<long long>(&left_result)) {
            if (auto right_val = std::any_cast<long long>(&right_result)) {
                return *left_val * *right_val;
            }
        }
        
        return std::any();
    }
    
    std::any visit_div(div_node *ctx) override {
        std::any left_result = ctx->lnode->accept(this);
        std::any right_result = ctx->rnode->accept(this);
        
        // Try double first
        if (auto left_val = std::any_cast<double>(&left_result)) {
            if (auto right_val = std::any_cast<double>(&right_result)) {
                return *left_val / *right_val;
            }
        }
        
        // Try long long
        if (auto left_val = std::any_cast<long long>(&left_result)) {
            if (auto right_val = std::any_cast<long long>(&right_result)) {
                return *left_val / *right_val;
            }
        }
        
        return std::any();
    }
    
    ~calculator() override = default;
};
