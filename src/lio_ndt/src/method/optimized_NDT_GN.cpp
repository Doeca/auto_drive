//
// Created by GitHub Copilot on 2025/10/27.
//
#include "lio_ndt/method/optimized_NDT_GN.h"

#include <pcl/common/transforms.h>

OptimizedNDTGN::OptimizedNDTGN()
    : ndt_ptr_(new pcl::NormalDistributionsTransform<pcl::PointXYZ, pcl::PointXYZ>)
{
    ndt_ptr_->setResolution(ndt_resolution_);
    ndt_ptr_->setStepSize(ndt_step_size_);
    ndt_ptr_->setMaximumIterations(max_iterations_);
    ndt_ptr_->setTransformationEpsilon(transformation_epsilon_);
}

bool OptimizedNDTGN::SetTargetCloud(const pcl::PointCloud<pcl::PointXYZ>::Ptr &target_cloud_ptr)
{
    if (!target_cloud_ptr)
    {
        return false;
    }

    target_cloud_ptr_ = target_cloud_ptr;
    ndt_ptr_->setInputTarget(target_cloud_ptr_);
    return true;
}

bool OptimizedNDTGN::Match(const pcl::PointCloud<pcl::PointXYZ>::Ptr &source_cloud_ptr,
                           const Eigen::Matrix4f &predict_pose,
                           pcl::PointCloud<pcl::PointXYZ>::Ptr &transformed_source_cloud_ptr,
                           Eigen::Matrix4f &result_pose)
{
    if (!source_cloud_ptr || !target_cloud_ptr_)
    {
        has_converge_ = false;
        return false;
    }

    if (!transformed_source_cloud_ptr)
    {
        transformed_source_cloud_ptr.reset(new pcl::PointCloud<pcl::PointXYZ>);
    }

    has_converge_ = false;
    source_cloud_ptr_ = source_cloud_ptr;

    ndt_ptr_->setInputSource(source_cloud_ptr_);

    pcl::PointCloud<pcl::PointXYZ>::Ptr aligned_cloud(new pcl::PointCloud<pcl::PointXYZ>);
    ndt_ptr_->align(*aligned_cloud, predict_pose);

    has_converge_ = ndt_ptr_->hasConverged();
    final_transformation_ = ndt_ptr_->getFinalTransformation();
    result_pose = final_transformation_;

    *transformed_source_cloud_ptr = *aligned_cloud;

    return has_converge_;
}

float OptimizedNDTGN::GetFitnessScore(float max_range) const
{
    if (!source_cloud_ptr_ || !target_cloud_ptr_ || !ndt_ptr_)
    {
        return std::numeric_limits<float>::max();
    }

    return ndt_ptr_->getFitnessScore(max_range);
}

void OptimizedNDTGN::SetMaxIterations(unsigned int iter)
{
    max_iterations_ = iter;
    ndt_ptr_->setMaximumIterations(max_iterations_);
}

void OptimizedNDTGN::SetMaxCorrespondDistance(float max_correspond_distance)
{
    max_correspond_distance_ = max_correspond_distance;
}

void OptimizedNDTGN::SetTransformationEpsilon(float transformation_epsilon)
{
    transformation_epsilon_ = transformation_epsilon;
    ndt_ptr_->setTransformationEpsilon(transformation_epsilon_);
}

bool OptimizedNDTGN::HasConverged() const
{
    return has_converge_;
}
