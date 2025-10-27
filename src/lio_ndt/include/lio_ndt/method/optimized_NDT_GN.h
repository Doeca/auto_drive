//
// Created by GitHub Copilot on 2025/10/27.
//
#ifndef OPTIMIZED_NDT_GN_H
#define OPTIMIZED_NDT_GN_H

#include <limits>
#include <memory>

#include <Eigen/Core>
#include <pcl/registration/ndt.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

class OptimizedNDTGN
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW

    OptimizedNDTGN();

    bool SetTargetCloud(const pcl::PointCloud<pcl::PointXYZ>::Ptr &target_cloud_ptr);

    bool Match(const pcl::PointCloud<pcl::PointXYZ>::Ptr &source_cloud_ptr,
               const Eigen::Matrix4f &predict_pose,
               pcl::PointCloud<pcl::PointXYZ>::Ptr &transformed_source_cloud_ptr,
               Eigen::Matrix4f &result_pose);

    float GetFitnessScore(float max_range = std::numeric_limits<float>::max()) const;

    void SetMaxIterations(unsigned int iter);

    void SetMaxCorrespondDistance(float max_correspond_distance);

    void SetTransformationEpsilon(float transformation_epsilon);

    bool HasConverged() const;

private:
    unsigned int max_iterations_{30};
    float max_correspond_distance_{2.0f};
    float transformation_epsilon_{1e-3f};
    float ndt_resolution_{1.0f};
    float ndt_step_size_{0.1f};

    bool has_converge_ = false;

    pcl::PointCloud<pcl::PointXYZ>::Ptr target_cloud_ptr_ = nullptr;
    pcl::PointCloud<pcl::PointXYZ>::Ptr source_cloud_ptr_ = nullptr;
    Eigen::Matrix4f final_transformation_ = Eigen::Matrix4f::Identity();

    pcl::NormalDistributionsTransform<pcl::PointXYZ, pcl::PointXYZ>::Ptr ndt_ptr_ = nullptr;
};

#endif // OPTIMIZED_NDT_GN_H
