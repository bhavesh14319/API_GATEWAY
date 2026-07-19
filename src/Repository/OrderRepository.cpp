#include "Repository/OrderRepository.h"




void OrderRepository::save(const Order & order){

    std::lock_guard<std::mutex> lock(m_mutex);

    m_orders[order.orderId]= order;
}


Order OrderRepository::getOrderById(int orderId) const{

    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_orders.find(orderId);

    if(it != m_orders.end()){
        return it->second;
    }

    return {};
}


std::vector<Order> OrderRepository::getAllOrders() const{

    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<Order> res;

    std::vector<Order> orders;

    for(auto it: m_orders){
        orders.push_back(it.second);

    }

    return orders;
    
}




