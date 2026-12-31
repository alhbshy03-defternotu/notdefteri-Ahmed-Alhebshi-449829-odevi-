#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct Dugum {
    Dugum(T d) : deger(std::move(d)) {}
    T deger;
    std::unique_ptr<Dugum> sonraki;
};

template<typename T>
class ListeYineleyici {
public:
    ListeYineleyici(Dugum<T>* d) : dugum_(d) {}
    T& operator*() const { return dugum_->deger; }
    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    Dugum<T>* dugum_;
};

// const liste için ayrı yineleyici
template<typename T>
class SabitListeYineleyici {
public:
    SabitListeYineleyici(const Dugum<T>* d) : dugum_(d) {}
    const T& operator*() const { return dugum_->deger; }
    SabitListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const SabitListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    const Dugum<T>* dugum_;
};

template<typename T>
class Liste {
public:
    Liste() = default;
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;

    T& ekleSona(T deger) {
        auto yeni = std::make_unique<Dugum<T>>(std::move(deger));
        Dugum<T>* ham = yeni.get();  // move'dan once almak lazim
        if (son_ == nullptr)
            bas_ = std::move(yeni);
        else
            son_->sonraki = std::move(yeni);
        son_ = ham;
        boyut_++;
        return ham->deger;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }
    SabitListeYineleyici<T> begin() const { return SabitListeYineleyici<T>(bas_.get()); }
    SabitListeYineleyici<T> end() const { return SabitListeYineleyici<T>(nullptr); }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;  // son elemani gosterir, sahibi degil
    std::size_t boyut_ = 0;
};

}  // namespace okul
