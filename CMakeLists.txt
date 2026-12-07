cmake_minimum_required(VERSION 3.21)
project(SmartDelivery VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Sql Svg PrintSupport Network Charts)

set(SMART_DELIVERY_SOURCES
    src/core/database.cpp
    src/core/database.h
    src/core/session.cpp
    src/core/session.h
    src/core/authservice.cpp
    src/core/authservice.h

    src/ui/theme.cpp
    src/ui/theme.h
    src/ui/fx.cpp
    src/ui/fx.h
    src/ui/appwindow.cpp
    src/ui/appwindow.h
    src/ui/loginview.cpp
    src/ui/loginview.h
    src/ui/shellview.cpp
    src/ui/shellview.h
    src/ui/sidebar.cpp
    src/ui/sidebar.h
    src/ui/modulepage.cpp
    src/ui/modulepage.h

    src/ui/widgets/animatedcard.cpp
    src/ui/widgets/animatedcard.h
    src/ui/widgets/statcard.cpp
    src/ui/widgets/statcard.h
    src/ui/widgets/actiontile.cpp
    src/ui/widgets/actiontile.h
    src/ui/widgets/heropanel.cpp
    src/ui/widgets/heropanel.h
    src/ui/widgets/pixelart.cpp
    src/ui/widgets/pixelart.h
    src/ui/widgets/toast.cpp
    src/ui/widgets/toast.h

    src/modules/accueil/accueilpage.cpp
    src/modules/accueil/accueilpage.h
    src/modules/commandes/commandespage.cpp
    src/modules/commandes/commandespage.h
    src/modules/commandes/commandespage.ui
    src/modules/reclamations/reclamationspage.cpp
    src/modules/reclamations/reclamationspage.h
    src/modules/reclamations/reclamationspage.ui
    src/modules/livraisons/livraisonspage.cpp
    src/modules/livraisons/livraisonspage.h
    src/modules/livraisons/livraisonspage.ui
    src/modules/clients/clientspage.cpp
    src/modules/clients/clientspage.h
    src/modules/clients/clientspage.ui
    src/modules/livreurs/livreurspage.cpp
    src/modules/livreurs/livreurspage.h
    src/modules/livreurs/livreurspage.ui

    resources/resources.qrc
)

qt_add_executable(SmartDelivery src/main.cpp ${SMART_DELIVERY_SOURCES})

target_include_directories(SmartDelivery PRIVATE src)
target_compile_definitions(SmartDelivery PRIVATE
    SMART_DELIVERY_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(SmartDelivery PRIVATE
    Qt6::Widgets Qt6::Sql Qt6::Svg Qt6::PrintSupport Qt6::Network Qt6::Charts)
set_target_properties(SmartDelivery PROPERTIES WIN32_EXECUTABLE ON)
