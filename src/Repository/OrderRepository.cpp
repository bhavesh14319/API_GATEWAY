#include "Repository/OrderRepository.h"




void OrderRepository::save(const Order & order){

    m_orders[order.orderId]= order;
}


Order OrderRepository::getOrderById(int orderId) const{
    auto it = m_orders.find(orderId);

    if(it != m_orders.end()){
        return it->second;
    }

    return {};
}


std::vector<Order> OrderRepository::getAllOrders() const{
    std::vector<Order> res;

    std::vector<Order> orders;

    for(auto it: m_orders){
        orders.push_back(it.second);

    }

    return orders;
    
}




