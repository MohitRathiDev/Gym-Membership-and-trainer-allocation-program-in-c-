#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// P44 - Gym Membership & Trainer Allocation (C++ console app)
// Compile: g++ -std=c++17 main.cpp -o gym
// Run:     gym.exe
// ============================================================

// ==================== Custom exceptions ====================
class TrainerOverloadException : public std::runtime_error {
public:
    explicit TrainerOverloadException(const std::string& message)
        : std::runtime_error(message) {}
};

class ExpiredMembershipException : public std::runtime_error {
public:
    explicit ExpiredMembershipException(const std::string& message)
        : std::runtime_error(message) {}
};

// ==================== Base class ====================
class Member {
private:
    std::string memberId;
    std::string name;
    double membershipFee;
    int validityInMonths;
    bool isActive;
    std::string assignedTrainerName = "None"; // helper for the final report

public:
    static int activeMemberCount; // ONE counter shared by all Member objects

    Member(std::string memberId, std::string name,
           double membershipFee, int validityInMonths)
        : memberId(std::move(memberId)),
          name(std::move(name)),
          membershipFee(membershipFee),
          validityInMonths(validityInMonths),
          isActive(validityInMonths > 0) {
        // NOTE: Gym::enrollMember() changes the static counter, not this constructor.
    }

    virtual ~Member() = default; // a base class with virtual methods needs a virtual destructor

    void cancelMembership() {
        if (!isActive) {
            std::cout << "  [Info] " << name << " already has an inactive membership.\n";
            return;
        }
        isActive = false;
        if (activeMemberCount > 0) {
            --activeMemberCount; // static variable changed from an object method
        }
        std::cout << "  [Cancelled] Membership of " << name << " cancelled.\n";
    }

    void renewMembership(int extraMonths) {
        if (extraMonths <= 0) {
            throw std::invalid_argument("Renewal months must be positive.");
        }
        validityInMonths += extraMonths;
        bool wasInactive = !isActive;
        isActive = true;
        if (wasInactive) {
            ++activeMemberCount; // renewing reactivates and counts the member again
        }
        std::cout << "  [Renewed] " << name << " renewed for " << extraMonths
                  << " month(s). Total validity: " << validityInMonths << " month(s).\n";
        if (wasInactive) {
            std::cout << "             Membership reactivated and counted again.\n";
        }
    }

    bool isValidMembership() const {
        return isActive && validityInMonths > 0;
    }

    void setAssignedTrainerName(const std::string& trainerName) {
        assignedTrainerName = trainerName;
    }

    const std::string& getMemberId() const { return memberId; }
    const std::string& getName() const { return name; }

    virtual std::string getMemberType() const { return "Member"; }

    std::string getStatusLine() const {
        std::ostringstream out;
        out << "  " << std::left << std::setw(5) << memberId
            << " | " << std::setw(6) << name
            << " | " << std::setw(7) << getMemberType()
            << " | $" << std::fixed << std::setprecision(0) << std::setw(7) << membershipFee
            << " | " << std::setw(11) << (std::to_string(validityInMonths) + " month(s)")
            << " | " << std::setw(5) << (isActive ? "Yes" : "No")
            << " | " << assignedTrainerName;
        return out.str();
    }
};

// A static data member must be defined exactly once, outside the class.
int Member::activeMemberCount = 0;

// ==================== Derived classes ====================
class BasicMember : public Member {
public:
    BasicMember(const std::string& id, const std::string& name)
        : Member(id, name, 999.0, 6) {} // base constructor with Basic fee / validity

    std::string getMemberType() const override { return "Basic"; }
};

class PremiumMember : public Member {
public:
    PremiumMember(const std::string& id, const std::string& name)
        : Member(id, name, 2499.0, 12) {} // base constructor with Premium fee / validity

    std::string getMemberType() const override { return "Premium"; }
};

class PTMember : public Member {
public:
    PTMember(const std::string& id, const std::string& name)
        : Member(id, name, 4999.0, 3) {} // base constructor with PT fee / validity

    std::string getMemberType() const override { return "PT"; }
};

// ==================== Trainer ====================
class Trainer {
private:
    std::string trainerId;
    std::string name;
    std::string specialization;
    int maxClientLoad;
    int currentClientLoad;
    std::vector<std::string> clientNames;

public:
    Trainer(std::string trainerId, std::string name,
            std::string specialization, int maxClientLoad)
        : trainerId(std::move(trainerId)),
          name(std::move(name)),
          specialization(std::move(specialization)),
          maxClientLoad(maxClientLoad),
          currentClientLoad(0) {}

    void assignMember(Member& member) {
        if (currentClientLoad >= maxClientLoad) {
            throw TrainerOverloadException(name + " (" + trainerId + ") already has "
                                           + std::to_string(currentClientLoad) + "/"
                                           + std::to_string(maxClientLoad) + " clients.");
        }
        ++currentClientLoad;
        clientNames.push_back(member.getName());
        member.setAssignedTrainerName(name);
        std::cout << "  [Assigned] " << member.getName() << " -> " << name
                  << " (" << specialization << ")\n";
    }

    const std::string& getTrainerId() const { return trainerId; }

    std::string toString() const {
        std::string clients = "[";
        for (std::size_t i = 0; i < clientNames.size(); ++i) {
            if (i > 0) {
                clients += ", ";
            }
            clients += clientNames[i];
        }
        clients += "]";

        std::ostringstream out;
        out << "  " << std::left << std::setw(5) << trainerId
            << " | " << std::setw(6) << name
            << " | " << std::setw(14) << specialization
            << " | " << std::setw(5)
            << (std::to_string(currentClientLoad) + "/" + std::to_string(maxClientLoad))
            << " | " << (clientNames.empty() ? "None" : clients);
        return out.str();
    }
};

// ==================== Gym manager (array/vector of objects) ====================
class Gym {
private:
    // The objects are created in main(); the gym keeps vectors of pointers to them.
    std::vector<Member*> members;
    std::vector<Trainer*> trainers;

    Member* findMember(const std::string& memberId) const {
        for (Member* member : members) {
            if (member->getMemberId() == memberId) {
                return member;
            }
        }
        return nullptr;
    }

    Trainer* findTrainer(const std::string& trainerId) const {
        for (Trainer* trainer : trainers) {
            if (trainer->getTrainerId() == trainerId) {
                return trainer;
            }
        }
        return nullptr;
    }

public:
    void addTrainer(Trainer* trainer) {
        trainers.push_back(trainer);
    }

    const std::vector<Trainer*>& getTrainers() const {
        return trainers;
    }

    void enrollMember(Member* member) {
        members.push_back(member);
        if (member->isValidMembership()) {
            ++Member::activeMemberCount; // increment the shared static counter
            std::cout << "  [Enrolled] " << member->getName() << " ("
                      << member->getMemberType() << ")\n";
        } else {
            std::cout << "  [Enrolled] " << member->getName()
                      << " with an expired membership (not counted as active)\n";
        }
    }

    void assignTrainer(const std::string& memberId, const std::string& trainerId) {
        Member* member = findMember(memberId);
        Trainer* trainer = findTrainer(trainerId);

        if (member == nullptr) {
            throw std::invalid_argument("No member found with id: " + memberId);
        }
        if (trainer == nullptr) {
            throw std::invalid_argument("No trainer found with id: " + trainerId);
        }
        if (!member->isValidMembership()) {
            throw ExpiredMembershipException("Member " + member->getName() + " (" + memberId
                                             + ") has an expired/inactive membership.");
        }
        trainer->assignMember(*member);
    }

    void cancelMembership(const std::string& memberId) {
        Member* member = findMember(memberId);
        if (member == nullptr) {
            std::cout << "  [Info] No member found with id: " << memberId << '\n';
            return;
        }
        member->cancelMembership();
    }

    void renewMembership(const std::string& memberId, int extraMonths) {
        Member* member = findMember(memberId);
        if (member == nullptr) {
            std::cout << "  [Info] No member found with id: " << memberId << '\n';
            return;
        }
        member->renewMembership(extraMonths);
    }

    void printFinalStatus() const {
        std::cout << "\n================ FINAL STATUS ================\n";
        std::cout << "Members:\n";
        std::cout << "  " << std::left << std::setw(5) << "ID"
                  << " | " << std::setw(6) << "Name"
                  << " | " << std::setw(7) << "Type"
                  << " | " << std::setw(8) << "Fee($)"
                  << " | " << std::setw(11) << "Validity"
                  << " | " << std::setw(5) << "Active"
                  << " | Trainer\n";
        std::cout << "  -----+------+-------+--------+-----------+-----+-------\n";
        for (Member* member : members) {
            std::cout << member->getStatusLine() << '\n';
        }

        std::cout << "\nTrainers:\n";
        std::cout << "  " << std::left << std::setw(5) << "ID"
                  << " | " << std::setw(6) << "Name"
                  << " | " << std::setw(14) << "Specialization"
                  << " | " << std::setw(5) << "Load"
                  << " | Clients\n";
        std::cout << "  -----+------+--------------+-----+--------\n";
        for (Trainer* trainer : trainers) {
            std::cout << trainer->toString() << '\n';
        }
        std::cout << "=============================================\n";
    }
};

// Keeps the exception handling for trainer assignment in one small place.
void assignSafely(Gym& gym, const std::string& memberId, const std::string& trainerId) {
    try {
        gym.assignTrainer(memberId, trainerId);
    } catch (const TrainerOverloadException& e) {
        std::cout << "  [Assign failed] " << e.what() << '\n';
    } catch (const ExpiredMembershipException& e) {
        std::cout << "  [Assign failed] " << e.what() << '\n';
    }
}

int main() {
    std::cout << "==========================================\n";
    std::cout << " Gym Membership & Trainer Allocation P44 \n";
    std::cout << "==========================================\n\n";

    Gym gym;

    // --- Create trainers ---
    Trainer cardioTrainer("T01", "Alice", "Cardio", 2);
    Trainer weightsTrainer("T02", "Bob", "Weightlifting", 1);
    Trainer yogaTrainer("T03", "Carol", "Yoga", 2);
    gym.addTrainer(&cardioTrainer);
    gym.addTrainer(&weightsTrainer);
    gym.addTrainer(&yogaTrainer);

    std::cout << "Registered trainers:\n";
    for (Trainer* trainer : gym.getTrainers()) {
        std::cout << trainer->toString() << '\n';
    }

    // --- Create members (each subclass calls the base constructor) ---
    BasicMember basic("M100", "Riya");
    PremiumMember premium("M200", "Kabir");
    PTMember pt("M300", "Asha");

    // --- Enroll them: the static counter increases here ---
    std::cout << "\nEnrolling members:\n";
    gym.enrollMember(&basic);
    gym.enrollMember(&premium);
    gym.enrollMember(&pt);
    std::cout << "Active member count after enrollment: " << Member::activeMemberCount << '\n';

    // --- Assign trainers; Bob is intentionally full (max = 1) ---
    std::cout << "\nTrainer assignments:\n";
    assignSafely(gym, "M300", "T02"); // Asha -> Bob (OK)
    assignSafely(gym, "M200", "T02"); // Bob is full -> TrainerOverloadException
    assignSafely(gym, "M200", "T01"); // Kabir -> Alice (OK)

    // --- Cancel one membership ---
    std::cout << "\nCancellation:\n";
    gym.cancelMembership("M100");
    std::cout << "Active member count after cancellation: " << Member::activeMemberCount << '\n';

    // --- An action on the cancelled membership is rejected ---
    std::cout << "\nAction on an inactive membership:\n";
    assignSafely(gym, "M100", "T01"); // ExpiredMembershipException

    // --- Renew another membership, then reactivate the cancelled one ---
    std::cout << "\nRenewals:\n";
    gym.renewMembership("M200", 6);
    gym.renewMembership("M100", 3);
    std::cout << "Active member count after renewals: " << Member::activeMemberCount << '\n';

    // --- Final status ---
    gym.printFinalStatus();

    return 0;
}
